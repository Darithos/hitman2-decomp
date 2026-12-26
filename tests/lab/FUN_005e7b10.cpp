// Differential test: FUN_005e7b10 (0x005E7B10, __thiscall(img), RET 4, no calls). Pure arithmetic on the image header fields; EAX = img. Counts are small and huge, and one case in six
// uses the SAME block for this and img (aliasing: the re-reads after the stores must match).
#include "lab.h"
#include "../../src/engine/FUN_005e7b10.cpp"

LAB_TEST(0x005E7B10, 126, FUN_005e7b10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E7B10;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t img[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(img, sizeof img);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, img, sizeof img);
        if (c.rng.below(3) == 0) { h2::wr<uint32_t>(img, 8, c.rng.below(10)); h2::wr<uint32_t>(img, 0x10, c.rng.below(10)); }
        uint8_t* s = (c.rng.below(6) == 0) ? img : self;
        const uint32_t a = (uint32_t)(uintptr_t)img;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, a); }, [&] { return h2::impl::FUN_005e7b10(s, nullptr, a); });
    }
}
