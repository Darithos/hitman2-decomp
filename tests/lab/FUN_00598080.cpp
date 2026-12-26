// Differential test: FUN_00598080 (0x00598080, three stack arguments (a1 float, a2 byte, a3 float), RET 12) against the original code. v = 0xFE967699; when the low byte of a2 is non-zero
// v = 0x00598260(a3) (thiscall, ECX = this, ONE stack argument, RET 4, float result in ST0: mocked at 0x00598099 with a float-returning mock); then 0x005985F0 (thiscall, ECX = this+0x4D,
// TWO stack arguments (v, a1), RET 8, writes the full EAX on both of its paths: mocked at 0x005980AF) and its EAX is returned. a2 covers 0, nonzero low byte, and nonzero upper bytes with a
// zero low byte. The mocks log ECX and the arguments, so argument order, receivers and the stored float (v) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598080.cpp"

LAB_TEST(0x00598080, 57, FUN_00598080) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00598080;
    lab::CallMocks cm;
    cm.mock(0x00598260, (void*)&lab::MockF32<0x00598260, uint32_t>::fn);
    cm.mock(0x005985F0, (void*)&lab::MockU32<0x005985F0, uint32_t, uint32_t>::fn);
    cm.sites({0x00598099, 0x005980AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = lab::specialF32(c.rng), a3 = lab::specialF32(c.rng);
        uint32_t a2;
        switch (c.rng.below(5)) {
            case 0: a2 = 0; break;
            case 1: a2 = c.rng.u32() & 0xFFFFFF00u; break;          // low byte zero, upper bytes junk
            case 2: a2 = 1; break;
            default: a2 = c.rng.u32() | 1u; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_00598080(self, nullptr, a1, a2, a3); });
    }
}
