// Differential test: FUN_00413040 (0x00413040, RET 8, __thiscall) against the original. Three direct callees return a float in ST0 (all __thiscall with one stack argument, RET 4; they read ECX): 0x00413090
// (site 0x0041304F, gets the whole key), 0x004130D0 (site 0x00413066) and 0x004130F0 (site 0x0041307D) (both get the low word). The mocks (lab::MockF32) log ECX and the argument and return a random float
// in ST0; the function stores it with fstp into `out`. Keys: kind 1, 2, 3, 0 and others (incl. 0xFFFF) with random low words. EAX = out (kinds 1..3) or the kind. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413040.cpp"

LAB_TEST(0x00413040, 75, FUN_00413040) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00413040;
    lab::CallMocks cm;
    cm.mock(0x00413090, (void*)&lab::MockF32<0x00413090, uint32_t>::fn);
    cm.mock(0x004130D0, (void*)&lab::MockF32<0x004130D0, uint32_t>::fn);
    cm.mock(0x004130F0, (void*)&lab::MockF32<0x004130F0, uint32_t>::fn);
    cm.sites({0x0041304F, 0x00413066, 0x0041307D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t kinds[6] = {1u, 2u, 3u, 0u, 4u, c.rng.u32() >> 16};
        const uint32_t key = (kinds[c.rng.below(6)] << 16) | (c.rng.u32() & 0xFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, out); }, [&] { return h2::impl::FUN_00413040(self, nullptr, key, out); });
    }
}
