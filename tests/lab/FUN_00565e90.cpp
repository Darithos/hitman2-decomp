// Differential test: FUN_00565e90 (0x00565E90): stores 0x0065D5B8 into [this], then `jmp 0x00567410` (mocked at the jmp site 0x00565E96 by a naked EAX pass-through, thiscall, RET 0).
// The original runs through lab::EaxThunk with a random entry EAX; the mock returns its entry EAX unchanged half of the time (like the real target), so the EAX at the jump is checked.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00565e90.cpp"

namespace {
uint32_t __cdecl H567410(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00567410, ecxv, eaxIn);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M567410() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H567410
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00565E90, 11, FUN_00565e90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00565E90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00567410, (void*)&M567410);
    cm.sites({0x00565E96});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00565e90(self, k); });
    }
}
