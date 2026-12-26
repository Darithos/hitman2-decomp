// Differential test: ZMoveOnSpline_vf186 (0x00593030) against the original code: values around both clamp bounds, NaNs (signalling too) and random bit patterns.
#include "lab.h"
#include "../../src/player/ZMoveOnSpline_vf186.cpp"

LAB_TEST(0x00593030, 151, ZMoveOnSpline_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00593030;
    lab::MockVT vtThis, vtObj;
    vtThis.set(173, (void*)&lab::MockVoid<173, uint32_t>::fn);
    vtThis.set(12, (void*)&lab::MockU32<12>::fn);                              // its EAX is the function's result
    vtObj.set(127, (void*)&lab::MockVoid<127, uint32_t>::fn);
    const uint32_t K1 = lab::get32((const void*)0x0063B7F0, 0), K2 = lab::get32((const void*)0x0063B7E8, 0);
    float f1, f2;
    memcpy(&f1, &K1, 4);
    memcpy(&f2, &K2, 4);
    alignas(16) uint8_t self[0x1A0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(self, 0x16F, (c.rng.below(3) == 0) ? nullptr : obj);       // unaligned fields
        if (c.rng.below(3) == 0) lab::put32(self, 0x16B, 0);
        uint32_t pBits;
        float p;
        switch (c.rng.below(13)) {
            case 0: p = f1; break;
            case 1: p = f1 - 1.0f; break;
            case 2: p = f1 + 0.25f; break;
            case 3: p = f2; break;
            case 4: p = f2 + 1.0f; break;
            case 5: p = f2 - 0.25f; break;
            case 6: pBits = 0x7FC00000u; memcpy(&p, &pBits, 4); break;
            case 7: pBits = 0x7FA00000u; memcpy(&p, &pBits, 4); break;      // signalling NaN: only compared and copied raw
            case 8: pBits = 0x80000000u; memcpy(&p, &pBits, 4); break;
            case 9: pBits = c.rng.u32(); memcpy(&p, &pBits, 4); break;
            default: p = c.rng.f(-2.0f, 3.0f); break;
        }
        memcpy(&pBits, &p, 4);
        if (c.rng.below(13) == 7) pBits = 0x7FA00000u;                        // (re)force a signalling NaN occasionally
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pBits); }, [&] { return h2::impl::ZMoveOnSpline_vf186(self, nullptr, pBits); });
    }
}
