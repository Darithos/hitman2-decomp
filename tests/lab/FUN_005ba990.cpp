// Differential test: FUN_005ba990 (0x005BA990): this[0x24..0x30) = src[0..12), this->0x3C |= 0x100000, EAX = src[2]. src is a separate block, or overlaps this+0x24.. at a random 4-byte shift
// (src before, inside and after the destination), so the interleaving of the reads and writes is compared too.
#include "lab.h"
#include "../../src/engine/FUN_005ba990.cpp"

LAB_TEST(0x005BA990, 31, FUN_005ba990) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005BA990;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        const uint8_t* src = other;
        const uint32_t m = c.rng.below(4);
        if (m == 0) src = self + 0x24 - 12 + 4 * c.rng.below(7);            // overlap with the destination: src from 12 bytes before to 12 bytes after
        else if (m == 1) src = self + 0x40;                                  // inside the object, no overlap
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_005ba990(self, nullptr, src); });
    }
}
