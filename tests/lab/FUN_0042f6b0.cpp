// Differential test: FUN_0042f6b0 (0x0042F6B0): writes the vtable pointer 0x00640300, then tail-jumps to 0x0043F030, mocked at the jmp site (0x0042F6B6).
// The real 0x0043F030 is mocked by a naked pass-through that returns its entry EAX unchanged half of the time (and logs it, so the EAX at the jump is checked
// directly), otherwise a random EAX. The original runs through lab::EaxThunk with a random entry EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0042f6b0.cpp"

namespace {
uint32_t __cdecl H43F030(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0043F030, ecxv, eaxIn);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M43F030() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H43F030
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042F6B0, 11, FUN_0042f6b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042F6B0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0043F030, (void*)&M43F030);
    cm.sites({0x0042F6B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042f6b0(self, k); });
    }
}
