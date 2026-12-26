// Differential test: ZPlayer_vf348 (0x0045F360) against the original code, including overlapping source / destination vectors.
#include "lab.h"
#include "../../src/player/ZPlayer_vf348.cpp"

namespace {
// Float bit patterns for the x87 expressions below: ordinary values, zeros, +-1, denormal, huge and infinities -- but no NaN inputs (two NaNs with
// different payloads meet differently at x87 and SSE; a NaN made by Inf-Inf or 0*Inf is always the same default NaN in both).
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}

// slot 33 rewrites b with finite floats, so the accumulation visibly depends on the call order
// (its result reaches EAX: a scripted full 32-bit value)
uint32_t __fastcall Slot33(void* self, void*, const void* a1, float* b) {
    lab::rec(33, self, a1, b);
    for (int k = 0; k < 3; ++k) b[k] = lab::retF();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045F360, 104, ZPlayer_vf348) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, void*);      // EAX = the vf33 result, compared in full
    const Fn original = (Fn)0x0045F360;
    lab::MockVT vt;
    vt.set(33, (void*)&Slot33);
    alignas(16) uint8_t self[0x5C0], a1[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::putp(self, 0, vt.slot);
        const bool ordinary = c.rng.below(3) != 0;
        lab::putF(self, 0x59D, ordinary ? c.rng.f(-10.0f, 10.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 6; ++k) lab::putF(a1, 0xC + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        uint8_t* b = a1 + 0x20;                                    // a separate vector ...
        switch (c.rng.below(6)) {                                  // ... or one that overlaps the source vector at a1 + 0xC
            case 0: b = a1 + 0xC; break;
            case 1: b = a1 + 0x10; break;
            case 2: b = a1 + 0x8; break;
            default: break;
        }
        if (b == a1 + 0x20) for (unsigned k = 0; k < 3; ++k) lab::putF(b, 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, b); }, [&] { return h2::impl::ZPlayer_vf348(self, nullptr, a1, b); });
    }
}
