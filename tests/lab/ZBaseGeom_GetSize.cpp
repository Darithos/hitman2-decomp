// Differential test: ZBaseGeom_GetSize (0x005BCC30) against the original: copies the dwords at this+0x40..0x48 to the caller's buffer, EAX = the buffer pointer.
// The buffer is either a separate block or overlaps the source triple inside the object's own block (the loads and stores are interleaved, so the overlap result depends on the order).
#include "lab.h"
#include "../../src/engine/ZBaseGeom_GetSize.cpp"

LAB_TEST(0x005BCC30, 24, ZBaseGeom_GetSize) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005BCC30;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t outb[0x20];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, outb, sizeof outb);
        uint8_t* self = arena + 0x10 + 4 * c.rng.below(16);
        uint8_t* out = c.rng.below(3) == 0 ? outb + c.rng.below(0x10) : self + 0x40 - 11 + c.rng.below(23);     // separate, or overlapping the source triple
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZBaseGeom_GetSize(self, nullptr, out); });
    }
}
