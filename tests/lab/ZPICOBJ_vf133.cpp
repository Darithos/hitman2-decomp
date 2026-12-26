// Differential test: ZPICOBJ_vf133 (0x0044B6B0) against the original code.
#include "lab.h"
#include "../../src/engine/ZPICOBJ_vf133.cpp"

LAB_TEST(0x0044B6B0, 200, ZPICOBJ_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, int32_t, int32_t, int32_t, void*, void*, void*, void*);   // EAX = (sample pointer & ~0xFF) | last sample (= *o3 value); the image is the same buffer in both runs, so compared by value
    const Fn original = (Fn)0x0044B6B0;
    alignas(16) uint8_t self[0x40], image[0x200], outs[4][4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(image, sizeof image);
    sc.add(outs, sizeof outs);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, image, sizeof image);
        lab::fill(c.rng, outs, sizeof outs);
        self[0x2E] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));          // 8-bit / 4-bit samples
        const uint8_t* base = image + 0x80;                          // in the middle so a negative x / row stays inside
        const int32_t x = (int32_t)c.rng.below(12) - 4, row = (int32_t)c.rng.below(5) - 1, pitch = (int32_t)c.rng.below(17);
        uint8_t* o[4] = {outs[0], outs[1], outs[2], outs[3]};
        if (c.rng.below(3) == 0) {                                   // outputs inside the image, near the samples being read
            const int32_t pr = (self[0x2E] ? (x >> 1) + row * (pitch >> 1) : x + row * pitch);
            const int32_t stride = self[0x2E] ? (pitch >> 1) : pitch;
            const int32_t cand[4] = {pr, pr + 1, pr + stride, pr + stride + 1};
            for (int k = 0; k < 4; ++k) if (c.rng.coin()) o[k] = image + 0x80 + cand[k];
        }
        lab::Both(c, sc, 0, [&] { return original(self, base, x, row, pitch, o[0], o[1], o[2], o[3]); },
                  [&] { return h2::impl::ZPICOBJ_vf133(self, nullptr, base, x, row, pitch, o[0], o[1], o[2], o[3]); });
    }
}
