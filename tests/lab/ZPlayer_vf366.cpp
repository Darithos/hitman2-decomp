// Differential test: ZPlayer_vf366 (0x0045F2D0) against the original code, with a mock vtable that logs the result vector bit by bit.
#include "lab.h"
#include "../../src/player/ZPlayer_vf366.cpp"

namespace {
// Float bit patterns for the x87 expressions below: ordinary values, zeros, +-1, denormal, huge and infinities -- but no NaN inputs (two NaNs with
// different payloads meet differently at x87 and SSE; a NaN made by Inf-Inf or 0*Inf is always the same default NaN in both).
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}

// slot 32 of the object: the vector lives on the caller's stack, so its floats are logged by value
uint32_t __fastcall Slot32(void* self, void*, const void* a1, const float* v) { lab::rec(32, self, a1, v[0], v[1], v[2]); return lab::ret32(); }   // its EAX is the result of vf366
} // namespace

LAB_TEST(0x0045F2D0, 127, ZPlayer_vf366) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x0045F2D0;
    lab::MockVT vtThis, vtObj;
    vtThis.set(9, (void*)&lab::MockPtr<9>::fn);
    vtObj.set(32, (void*)&Slot32);
    alignas(16) uint8_t self[0x5C0], a1[0x20], b[0x10], obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(b, sizeof b);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        const bool ordinary = c.rng.below(3) != 0;
        lab::putF(self, 0x59D, ordinary ? c.rng.f(-10.0f, 10.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 3; ++k) lab::putF(a1, 0xC + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 3; ++k) lab::putF(b, 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, b); }, [&] { return h2::impl::ZPlayer_vf366(self, nullptr, a1, b); });
    }
}
