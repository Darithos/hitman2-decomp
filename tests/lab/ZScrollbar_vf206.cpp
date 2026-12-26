// Differential test: ZScrollbar_vf206 (0x004C0150) against the original code: x equal to K1, negative and positive steps, NaN / infinities; the stored position is compared bit by bit.
// EAX is compared fully: the vf205 result, or on the x == K1 path (caller's EAX & 0xFFFF0000) | x87 status word (the original is called through an EaxThunk with a known EAX,
// and both sides start with `fnclex` so the sticky exception bits of earlier operations do not differ).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZScrollbar_vf206.cpp"

static inline void clearX87() { __asm { fnclex } }

LAB_TEST(0x004C0150, 105, ZScrollbar_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004C0150);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(205, (void*)&lab::MockU32<205>::fn);
    const uint32_t K1b = lab::get32((const void*)0x0063B7F0, 0);
    float K1;
    memcpy(&K1, &K1b, 4);
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0xC0, (c.rng.below(5) == 0) ? c.rng.u32() : c.rng.below(100));
        lab::putF(self, 0xBC, c.rng.f(-50.0f, 150.0f));                // the current position: a finite float (a NaN there would meet a NaN x in the sum)
        uint32_t xb;
        float x;
        switch (c.rng.below(10)) {
            case 0: x = K1; break;
            case 1: x = c.rng.f(-200.0f, 0.0f); break;                  // negative: may drive the sum below K1
            case 2: x = c.rng.f(0.0f, 200.0f); break;
            case 3: xb = 0x7FC00000u; memcpy(&x, &xb, 4); break;
            case 4: xb = 0x7F800000u; memcpy(&x, &xb, 4); break;
            case 5: xb = 0xFF800000u; memcpy(&x, &xb, 4); break;
            case 6: xb = 0x80000000u; memcpy(&x, &xb, 4); break;        // -0 (equal to +0)
            default: x = c.rng.f(-30.0f, 60.0f); break;
        }
        memcpy(&xb, &x, 4);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87(); return original(self, xb); }, [&] { clearX87(); return h2::impl::ZScrollbar_vf206(self, k, xb); });
    }
}
