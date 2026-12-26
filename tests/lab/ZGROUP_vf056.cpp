// Differential test: ZGROUP_vf056 (0x00440DE0) against the original code, with a mock vtable that logs the two result vectors bit by bit.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf056.cpp"

namespace {
// Float bit patterns for the x87 chains below: ordinary values, zeros, +-1, denormal, huge and infinities -- but no NaN inputs (two NaNs with different
// payloads meet differently at x87 and SSE; a NaN made by Inf-Inf or 0*Inf is always the same default NaN in both).
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}

// slot 127 of the target: the two vectors live on the caller's stack, so their floats are logged by value
// its result is the EAX of the whole function on the full path, so it is scripted (not noise)
uint32_t __fastcall Slot127(void* self, void*, const void* m, const float* v1, const float* v2) {
    lab::rec(127, self, m, v1[0], v1[1], v1[2], v2[0], v2[1], v2[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00440DE0, 289, ZGROUP_vf056) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, const void*, const void*);   // EAX = this->0x14 (early exits) or the result of vf127
    const Fn original = (Fn)0x00440DE0;
    lab::MockVT vt;
    vt.set(127, (void*)&Slot127);
    alignas(16) uint8_t self[0x40], owner[0x60], target[0x40], mat[0x30], off[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(target, sizeof target);
    sc.add(mat, sizeof mat);
    sc.add(off, sizeof off);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(self, 0x8, owner);
        lab::putp(target, 0, vt.slot);
        uint32_t flags = c.rng.u32();
        flags = (c.rng.below(5) == 0) ? (flags & ~1u) : (flags | 1u);        // bit 0 mostly set; bits 2 / 3 random
        lab::put32(self, 0x14, flags);
        const bool ordinary = c.rng.below(3) != 0;
        for (unsigned k = 0; k < 9; ++k) lab::putF(mat, 4 * k, ordinary ? c.rng.f(-10.0f, 10.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 3; ++k) lab::putF(off, 4 * k, ordinary ? c.rng.f(-10.0f, 10.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 3; ++k) lab::putF(owner, 0x30 + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        for (unsigned k = 0; k < 3; ++k) lab::putF(owner, 0x40 + 4 * k, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target, unused, mat, off); }, [&] { return h2::impl::ZGROUP_vf056(self, nullptr, target, unused, mat, off); });
    }
}
