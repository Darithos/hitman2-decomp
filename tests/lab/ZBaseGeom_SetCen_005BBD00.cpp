// Differential test: ZBaseGeom_SetCen_005BBD00 (0x005BBD00) against the original: copies the three dwords of a vector to this+0x30 / +0x34 / +0x38 (load, store, load, store, ...), flag 0x100000 ORed
// into this+0x3C, EAX = the vector's third dword. The vector is a separate block or overlaps the object's own destination / flags dwords (the interleaving decides the result).
#include "lab.h"
#include "../../src/engine/ZBaseGeom_SetCen_005BBD00.cpp"

LAB_TEST(0x005BBD00, 31, ZBaseGeom_SetCen_005BBD00) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005BBD00;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t vb[0x20];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(vb, sizeof vb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, vb, sizeof vb);
        uint8_t* self = arena + 0x10 + 4 * c.rng.below(16);
        if (c.rng.below(5) == 0) lab::put32(self, 0x3C, 0);
        uint8_t* v = c.rng.below(3) == 0 ? vb + c.rng.below(0x10) : self + 0x30 - 11 + c.rng.below(23);   // separate, or overlapping the destination triple / the flags dword
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZBaseGeom_SetCen_005BBD00(self, nullptr, v); });
    }
}
