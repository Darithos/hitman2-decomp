// Differential test: ZOctree_SetOrigin (0x005C9130) against the original: copies the three dwords of a vector to this+4 / +8 / +0xC (load, store, load, store, ...), EAX = the vector's third
// dword. The vector is a separate block or overlaps the destination triple (the interleaving decides the result).
#include "lab.h"
#include "../../src/engine/ZOctree_SetOrigin.cpp"

LAB_TEST(0x005C9130, 24, ZOctree_SetOrigin) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C9130;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t vb[0x20];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(vb, sizeof vb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, vb, sizeof vb);
        uint8_t* self = arena + 0x20 + 4 * c.rng.below(16);
        uint8_t* v = c.rng.below(3) == 0 ? vb + c.rng.below(0x10) : self + 4 - 11 + c.rng.below(23);   // separate, or overlapping the destination triple
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZOctree_SetOrigin(self, nullptr, v); });
    }
}
