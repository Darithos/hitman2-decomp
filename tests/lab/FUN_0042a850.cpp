// Differential test: FUN_0042a850 (0x0042A850) against the original code. __thiscall, no stack argument, plain RET. Stores the vtable 0x0063F650 at this+0; when [this+4] is non-null it calls
// operator_delete (0x004029D0: __cdecl, one argument), mocked at 0x0042A85E by a NAKED pass-through that sometimes returns the EAX it was entered with (the real one returns the EAX of the system
// heap's slot 3, which writes only AL). The original never writes EAX before that call, so it is entered through lab::EaxThunk with a random EAX K, ours gets K as `entryEax`: the null path
// must return K itself, the other path the (possibly pass-through) delete result, all 32 bits compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0042a850.cpp"

namespace {
uint32_t __cdecl HDel(uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x004029D0, nullptr, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                        // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MDelete() {                                  // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HDel
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042A850, 21, FUN_0042a850) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042A850);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDelete);
    cm.sites({0x0042A85E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self, 4, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042a850(self, k); });
    }
}
