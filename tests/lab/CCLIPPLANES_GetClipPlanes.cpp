// Differential test: CCLIPPLANES_GetClipPlanes (0x0042FE70), __thiscall, one out pointer, RET 4. No calls, no globals. The plane count [this+4] is 0 (early exit, EAX = 0) or 1..8; the index table at this+8 holds small
// indices (0..15) so every table read stays inside the 0x400-byte object; the out array lives in its own block and is compared after the call (4 dwords per plane, in order). EAX = the count, compared in full.
#include "lab.h"
#include "../../src/engine/CCLIPPLANES_GetClipPlanes.cpp"

LAB_TEST(0x0042FE70, 89, CCLIPPLANES_GetClipPlanes) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x0042FE70;
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t outBlk[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outBlk, sizeof outBlk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        const uint32_t n = c.rng.below(5) == 0 ? 0u : 1u + c.rng.below(8);
        lab::put32(self, 4, n);
        for (uint32_t k = 0; k < 8; ++k) lab::put32(self, 8 + 4 * k, c.rng.below(16));
        uint32_t* const out = reinterpret_cast<uint32_t*>(outBlk + 4 * c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::CCLIPPLANES_GetClipPlanes(self, nullptr, out); });
    }
}
