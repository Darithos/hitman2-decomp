// Differential test: ZScrollbar_vf211 (0x004C00F0) against the original code: values around both clamp bounds, NaNs (signalling too), infinities and random bit patterns.
#include "lab.h"
#include "../../src/engine/ZScrollbar_vf211.cpp"

LAB_TEST(0x004C00F0, 75, ZScrollbar_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C00F0;
    lab::MockVT vt;
    vt.set(205, (void*)&lab::MockU32<205>::fn);
    const uint32_t K1b = lab::get32((const void*)0x0063B7F0, 0), K2b = lab::get32((const void*)0x0063B7E8, 0);
    float K1, K2;
    memcpy(&K1, &K1b, 4);
    memcpy(&K2, &K2b, 4);
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = c.rng.below(5);
        lab::put32(self, 0xC0, (m == 0) ? c.rng.u32() : (m == 1) ? 0u : c.rng.below(5000));      // ints: random, zero, small
        uint32_t xb;
        float x;
        switch (c.rng.below(14)) {
            case 0: x = K1; break;
            case 1: x = K1 - 1.0f; break;
            case 2: x = K1 + 0.25f; break;
            case 3: x = K2; break;
            case 4: x = K2 + 1.0f; break;
            case 5: x = K2 - 0.25f; break;
            case 6: xb = 0x7FC00000u; memcpy(&x, &xb, 4); break;
            case 7: xb = 0x7FA00000u; memcpy(&x, &xb, 4); break;         // signalling NaN
            case 8: xb = 0x7F800000u; memcpy(&x, &xb, 4); break;
            case 9: xb = 0xFF800000u; memcpy(&x, &xb, 4); break;
            case 10: xb = c.rng.u32(); memcpy(&x, &xb, 4); break;
            default: x = c.rng.f(-2.0f, 3.0f); break;
        }
        memcpy(&xb, &x, 4);
        if (c.rng.below(14) == 7) xb = 0x7FA00000u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, xb); }, [&] { return h2::impl::ZScrollbar_vf211(self, nullptr, xb); });
    }
}
