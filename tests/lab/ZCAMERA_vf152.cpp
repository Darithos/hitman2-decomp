// Differential test: ZCAMERA_vf152 (0x00430820) against the original code. Signalling-NaN inputs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf152.cpp"

LAB_TEST(0x00430820, 94, ZCAMERA_vf152) {
    typedef void*(__thiscall * Fn)(void*, void*, const void*);       // EAX = src (bit 0 of self+0x44 set) or dst
    const Fn original = (Fn)0x00430820;
    alignas(16) uint8_t self[0x60], dst[0x10], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    sc.add(src, sizeof src);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, src, sizeof src);
        self[0x44] = (uint8_t)((self[0x44] & 0xFE) | (c.rng.coin() ? 1 : 0));
        const uint32_t mode = c.rng.below(3);
        if (mode == 0) {                                             // ordinary values; depth sometimes below the 0.001 clamp
            lab::putF(self, 0x38, c.rng.f(0.5f, 4.0f));
            lab::putF(self, 0x3C, c.rng.f(0.5f, 4.0f));
            lab::putF(self, 0x54, c.rng.f(0.5f, 10.0f));
            lab::putF(src, 0x0, c.rng.f(-100.0f, 100.0f));
            lab::putF(src, 0x4, c.rng.f(-100.0f, 100.0f));
            lab::putF(src, 0x8, c.rng.coin() ? c.rng.f(0.5f, 20.0f) : c.rng.f(-0.01f, 0.002f));
        } else if (mode == 1) {                                      // NaN / Inf / zeros / denormals anywhere
            if (c.rng.below(3) == 0) lab::put32(self, 0x38, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(self, 0x3C, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(self, 0x54, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(src, 0x0, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(src, 0x4, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(src, 0x8, lab::specialF32q(c.rng));
        }
        for (uint32_t o : {0x38u, 0x3Cu, 0x54u}) lab::quietF32(self, o);
        for (uint32_t o : {0x0u, 0x4u, 0x8u}) lab::quietF32(src, o);
        uint8_t* d = dst;
        const uint8_t* s = src;
        switch (c.rng.below(8)) {                                    // dst overlapping src: dst[0] is written before src[1] is read
            case 0: d = src; break;
            case 1: d = src - 4; break;
            case 2: s = dst; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, d, s); }, [&] { return h2::impl::ZCAMERA_vf152(self, nullptr, d, s); });   // same buffers for both: the returned pointers compare by value
    }
}
