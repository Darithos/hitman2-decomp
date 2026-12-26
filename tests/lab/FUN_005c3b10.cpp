// Differential test: FUN_005c3b10 (0x005C3B10, 2D distance: sqrt((ax-bx)^2 + (ay-by)^2) via a rounded-to-float argument and 0x00412F90). A true register convention (ECX = a, EDX = b), plain RET, the result is a
// float in ST0. 0x00412F90 (__stdcall float sqrt, RET 4, ECX not read) is mocked at its call site 0x005C3B2C by a __stdcall(float) mock that logs the argument bits and returns a random float in ST0; the log therefore shows
// the exact float the sum was rounded to. The ST0 result is stored as a float and compared bitwise. Inputs: special patterns (zeros, +-1, denormal, huge, quiet NaN, infinities) and ordinary random floats;
// signalling NaNs are excluded (a chain of x87 operations, lab convention). Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c3b10.cpp"

namespace {
float __stdcall MSqrt(float x) {
    lab::rec(0x00412F90, nullptr, x);
    return lab::retF();
}
void PutIn(lab::Rng& r, uint8_t* p, int k) {
    switch (r.below(4)) {
        case 0: lab::put32(p, k * 4, lab::specialF32q(r)); break;
        case 1: lab::putF(p, k * 4, r.f(-1.0e3f, 1.0e3f)); break;
        case 2: lab::putF(p, k * 4, r.f(-1.0f, 1.0f) * 1.0e-20f); break;
        default: lab::putF(p, k * 4, r.f(-100.0f, 100.0f)); break;
    }
}
} // namespace

LAB_TEST(0x005C3B10, 34, FUN_005c3b10) {
    typedef float(__fastcall * Fn)(const void*, const void*);
    const Fn original = (Fn)0x005C3B10;
    lab::CallMocks cm;
    cm.mock(0x00412F90, (void*)&MSqrt);
    cm.sites({0x005C3B2C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t a[0x10];
    alignas(16) uint8_t b[0x10];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        for (int k = 0; k < 2; ++k) { PutIn(c.rng, a, k); PutIn(c.rng, b, k); }
        if (c.rng.below(8) == 0) memcpy(b, a, 8);                       // identical points: dx = dy = 0
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float f = original(a, b); uint32_t u; memcpy(&u, &f, 4); return u; },
                  [&] { const float f = h2::impl::FUN_005c3b10(a, b); uint32_t u; memcpy(&u, &f, 4); return u; });
    }
}
