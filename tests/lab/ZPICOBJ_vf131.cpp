// Differential test: ZPICOBJ_vf131 (0x0044B5D0) against the original code. x87: per color channel the original does FILD (b - a) / FMUL m32 (t) / FIADD (a) and truncates with the real
// _ftol (0x005A145C, not mocked: a pure routine that runs for real on both sides); ours runs the same FILD / FMUL / FIADD / call _ftol sequence in four __asm blocks. The packed
// result (res4 | res3 << 8 | res1 << 16 | res2 << 24, NOT masked per channel) is compared in full. Colors cover: random, equal colors, 0x00 / 0xFF channels, one channel apart;
// t covers: uniform [0,1], exact 0 / 1, 1/255 grid neighbours (+-1 ulp: truncation edge cases at the live x87 precision), negatives, > 1, huge (wrapping to the low dword of the int64),
// NaN (quiet and signalling), infinity, denormals. Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "../../src/engine/ZPICOBJ_vf131.cpp"

namespace {
uint32_t vf131_t(lab::Rng& r) {
    uint32_t bits = 0;
    float f;
    switch (r.below(10)) {
        case 0: f = r.f(0.0f, 1.0f); break;
        case 1: f = (float)r.below(256) / 255.0f; break;                                          // exact grid k/255
        case 2: {                                                                                  // grid +- 1 ulp
            f = (float)r.below(256) / 255.0f;
            memcpy(&bits, &f, 4);
            bits += (uint32_t)((int)r.below(5) - 2);
            memcpy(&f, &bits, 4);
        } break;
        case 3: f = r.f(-2.0f, 3.0f); break;
        case 4: f = r.f(-1.0e6f, 1.0e6f); break;
        case 5: { static const float big[] = {1.0e9f, 4.0e9f, 1.0e12f, 1.0e19f, 1.0e30f, -1.0e9f, -1.0e19f, -1.0e30f}; f = big[r.below(8)]; } break;
        case 6: return lab::specialF32(r);                                                         // zeros, +-1, denormal, NaN (also signalling), inf
        case 7: f = (r.below(2) == 0) ? 1.0f : 0.0f; break;
        case 8: f = r.f(0.0f, 1.0f) * 0.01f; break;
        default: f = r.f(0.0f, 1.0f); break;
    }
    memcpy(&bits, &f, 4);
    return bits;
}
uint32_t vf131_color(lab::Rng& r, uint32_t other) {
    switch (r.below(6)) {
        case 0: return other;                                                                      // equal colors: all differences zero
        case 1: return other ^ (0x01u << (8 * r.below(4)));                                        // one channel one apart
        case 2: return r.coin() ? 0x00000000u : 0xFFFFFFFFu;
        case 3: return (r.u32() & 0xFF00FF00u) | (r.coin() ? 0x00FF00FFu : 0u);                    // extreme channels
        default: return r.u32();
    }
}
} // namespace

LAB_TEST(0x0044B5D0, 217, ZPICOBJ_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044B5D0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 14000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        const uint32_t b = vf131_color(c.rng, a);
        const uint32_t t = vf131_t(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, t); }, [&] { return h2::impl::ZPICOBJ_vf131(self, nullptr, a, b, t); });
    }
}
