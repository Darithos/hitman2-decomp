// Differential test: FUN_005bda20 (0x005BDA20): p = this->0x50; EAX = p == 0 ? 0 : [p+0x54]. The link is null a third of the time, else it points at a mock block (also at this itself).
#include "lab.h"
#include "../../src/engine/FUN_005bda20.cpp"

LAB_TEST(0x005BDA20, 12, FUN_005bda20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDA20;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t par[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(par, sizeof par);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, par, sizeof par);
        switch (c.rng.below(6)) {
            case 0: case 1: lab::put32(self, 0x50, 0); break;
            case 2: lab::putp(self, 0x50, self); break;
            default: lab::putp(self, 0x50, par); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bda20(self, nullptr); });
    }
}
