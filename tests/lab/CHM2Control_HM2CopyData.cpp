// Differential test: CHM2Control_HM2CopyData (0x00533D10, RET 4) against the original code. No calls. The source is a separate block, or overlaps the object (src = this-4: the second read
// sees the first write; src = this: self copy; src = this+4); the full EAX (= the second dword read) and the post-state are compared.
#include "lab.h"
#include "../../src/ui/CHM2Control_HM2CopyData.cpp"

LAB_TEST(0x00533D10, 19, CHM2Control_HM2CopyData) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00533D10;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t other[0x40];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, other, sizeof other);
        uint8_t* const self = arena + 0x40;
        const uint8_t* src = other;
        switch (c.rng.below(4)) {
            case 0: src = self - 4; break;
            case 1: src = self; break;
            case 2: src = self + 4; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::CHM2Control_HM2CopyData(self, nullptr, src); });
    }
}
