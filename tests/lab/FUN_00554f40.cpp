// Differential test: FUN_00554f40 (0x00554F40, __thiscall, RET 8) against the original code. The table at 0x00692E24 (stride 8, only the first dword of each entry is read) is declared over
// 16 entries and randomised per iteration; the index a2 is driven over all of them. 0x00554B50 (__thiscall, RET 8, two stack arguments) is mocked with its arguments and ECX logged, so the
// looked-up dword, a1 and the receiver are compared; EAX = a1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00554f40.cpp"

LAB_TEST(0x00554F40, 29, FUN_00554f40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00554F40;
    lab::CallMocks cm;
    cm.mock(0x00554B50, (void*)&lab::MockU32<0x00554B50, uint32_t, uint32_t>::fn);   // __thiscall, RET 8; the result is dead in the original (EAX is reloaded from ESI)
    cm.sites({0x00554F52});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x00692E24, 8 * 16);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (i < 16) ? (uint32_t)i : c.rng.below(16);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00554f40(self, nullptr, a1, a2); });
    }
}
