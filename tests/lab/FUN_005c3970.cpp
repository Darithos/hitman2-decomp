// Differential test: FUN_005c3970 (0x005C3970, FSINCOS: sin -> [ECX], cos -> [EDX]) against the original code. A true register convention with one float on the stack (RET 4); no EAX result (void: the original
// never writes EAX). The angle is driven through special values (zeros, +-1, denormal, large but < 2^63, quiet NaN) and random floats in several ranges; the stored bits are compared through the post-state, the x87 tag
// word through lab::Both. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "../../src/engine/FUN_005c3970.cpp"

LAB_TEST(0x005C3970, 13, FUN_005c3970) {
    typedef void(__fastcall * Fn)(void*, void*, float);
    const Fn original = (Fn)0x005C3970;
    alignas(16) uint8_t outs[0x20];
    lab::Scene sc;
    sc.add(outs, sizeof outs);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, outs, sizeof outs);
        float a;
        switch (c.rng.below(6)) {
            case 0: { const uint32_t b = lab::specialF32q(c.rng); memcpy(&a, &b, 4); if (!(std::fabs(a) < 1.0e18f) && a == a) a = 7.5f; break; }
            case 1: a = c.rng.f(-7.0f, 7.0f); break;
            case 2: a = c.rng.f(-1000.0f, 1000.0f); break;
            case 3: a = c.rng.f(-1.0e6f, 1.0e6f) * 1.0e10f; break;
            case 4: a = 1.0e-30f * c.rng.f(-1.0f, 1.0f); break;
            default: a = c.rng.f(-1.6f, 1.6f); break;
        }
        float* s = reinterpret_cast<float*>(outs);
        float* co = reinterpret_cast<float*>(outs + 8);
        lab::Both(c, sc, c.rng.u32(), [&] { original(s, co, a); }, [&] { h2::impl::FUN_005c3970(s, co, a); });
    }
}
