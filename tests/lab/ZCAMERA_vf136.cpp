// Differential test: ZCAMERA_vf136 (0x00430BA0) against the original code. The float at src[3] is passed through FLD/FST in the original, which turns a
// signalling NaN into a quiet one; only quiet NaNs are used (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf136.cpp"

LAB_TEST(0x00430BA0, 54, ZCAMERA_vf136) {
    typedef const void*(__thiscall * Fn)(void*, const void*);       // EAX = src (the argument); the lab compares it by address (same buffers for both runs)
    const Fn original = (Fn)0x00430BA0;
    alignas(16) uint8_t self[0x1A0], buf[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        switch (c.rng.below(3)) {
            case 0: lab::putF(buf, 0x8, c.rng.f(0.5f, 10.0f)); lab::putF(buf, 0xC, c.rng.f(-100.0f, 100.0f)); break;
            case 1: lab::put32(buf, 0x8, lab::specialF32q(c.rng)); lab::put32(buf, 0xC, lab::specialF32q(c.rng)); break;
            default: break;
        }
        lab::quietF32(buf, 0x8);
        lab::quietF32(buf, 0xC);
        const uint8_t* src = buf;
        switch (c.rng.below(8)) {                                  // source overlapping the camera fields: later reads see the earlier stores
            case 0: src = self + 0x169; break;
            case 1: src = self + 0x16D; break;
            case 2: src = self + 0x171; break;
            case 3: src = self + 0x165; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, src); }, [&] { return h2::impl::ZCAMERA_vf136(self, nullptr, src); });
    }
}
