// Differential test: FUN_0042c290 (0x0042C290, destructor body: vtable reset + operator_delete of this+0xC) against the original code.
// EAX is the caller's EAX on entry (lab::EaxThunk) when there is no buffer, else operator_delete's result: 0x004029D0 is a NAKED __cdecl mock that logs the pointer and its entry EAX
// and, like the real function, sometimes returns WITHOUT writing EAX / writes only AL / all of EAX. Full EAX compared; the vtable store is compared through the Scene block.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0042c290.cpp"

namespace {
uint32_t __cdecl HDel(uint32_t eaxIn, void* p) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDel() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        call HDel
                                        add  esp, 8
                                        ret } }
} // namespace

LAB_TEST(0x0042C290, 21, FUN_0042c290) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042C290);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x0042C29E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x0C, 0);               // no buffer: the original returns the caller's EAX
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042c290(self, k); });
    }
}
