// Differential test: ZLNKWHANDS_vf286 (0x00481B20) against the original code. The only call, 0x0046FF80 (__thiscall, ECX = this+0x310, SIX stack dwords: this, a1..a5; RET 0x18), is mocked;
// the mock logs ECX and all six dwords (so the argument order and the 16-byte block a2..a5 are checked) and returns a random full EAX, which the function must return unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf286.cpp"

LAB_TEST(0x00481B20, 52, ZLNKWHANDS_vf286) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00481B20;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0046FF80, (void*)&lab::MockU32<0x0046FF80, U, U, U, U, U, U>::fn);
    cm.sites({0x00481B4C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const U a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZLNKWHANDS_vf286(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
