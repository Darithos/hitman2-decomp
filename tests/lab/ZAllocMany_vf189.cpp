// Differential test: ZAllocMany_vf189 (0x0042C790) against the original code. `or [ecx+8],1 ; ret`: post-state and EAX = the caller's EAX (random, via lab::EaxThunk).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZAllocMany_vf189.cpp"

LAB_TEST(0x0042C790, 5, ZAllocMany_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042C790);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0u);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 1u);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFEu);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAllocMany_vf189(self, k); });
    }
}
