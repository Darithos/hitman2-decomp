// Differential test: ZCAMERA_vf154 (0x004308D0) against the original code. Signalling-NaN inputs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf154.cpp"

LAB_TEST(0x004308D0, 104, ZCAMERA_vf154) {
    typedef void*(__thiscall * Fn)(void*, void*, void*);          // EAX = out (orthographic) / io (perspective)
    const Fn original = (Fn)0x004308D0;
    alignas(16) uint8_t self[0x60], io[0x10], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(io, sizeof io);
    sc.add(out, sizeof out);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, io, sizeof io);
        lab::fill(c.rng, out, sizeof out);
        const bool ortho = c.rng.coin();
        self[0x44] = (uint8_t)((self[0x44] & 0xFE) | (ortho ? 1 : 0));
        const uint32_t mode = c.rng.below(3);
        if (mode == 0) {
            lab::putF(self, 0x38, c.rng.f(0.5f, 4.0f));
            lab::putF(self, 0x3C, c.rng.f(0.5f, 4.0f));
            lab::putF(self, 0x54, c.rng.f(0.5f, 10.0f));
            lab::putF(io, 0x0, c.rng.f(-100.0f, 100.0f));
            lab::putF(io, 0x4, c.rng.f(-100.0f, 100.0f));
        } else if (mode == 1) {                                      // NaN / Inf / zeros / denormals anywhere
            if (c.rng.below(3) == 0) lab::put32(self, 0x38, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(self, 0x3C, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(self, 0x54, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(io, 0x0, lab::specialF32q(c.rng));
            if (c.rng.below(3) == 0) lab::put32(io, 0x4, lab::specialF32q(c.rng));
        }
        for (uint32_t k : {0x38u, 0x3Cu, 0x54u}) lab::quietF32(self, k);
        for (uint32_t k : {0x0u, 0x4u}) lab::quietF32(io, k);
        uint8_t* o = out;
        switch (c.rng.below(8)) {                                    // output null (orthographic only: the perspective path never checks it) / overlapping io
            case 0: if (ortho) o = nullptr; break;
            case 1: o = io; break;
            case 2: o = io + 4; break;
            case 3: o = io - 4; break;
            default: break;
        }
        // EAX: `out` on the orthographic path (0 when out is null), `io` on the perspective path; all of them point into the Scene, so compared by value.
        lab::Both(c, sc, 0, [&] { return original(self, io, o); }, [&] { return h2::impl::ZCAMERA_vf154(self, nullptr, io, o); });
    }
}
