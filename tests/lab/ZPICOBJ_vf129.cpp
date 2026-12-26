// Differential test: ZPICOBJ_vf129 (0x0044BA00) against the original code, with a mock vtable that rewrites and logs the local vector (no NaN inputs, see canonF).
#include "lab.h"
#include "../../src/engine/ZPICOBJ_vf129.cpp"

namespace {
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}
// slot 36: the local lives on the caller's stack; the callee rewrites x and y with finite floats (z is left alone); slot 128 logs the final vector by value
void __fastcall Slot36(void* self, void*, float* v) {
    lab::rec(36, self, v[0], v[1], v[2]);
    if (lab::ret32() & 1) { v[0] = lab::retF(); v[1] = lab::retF(); }
}
uint32_t __fastcall Slot128(void* self, void*, const uint32_t* v, uint32_t a2) { lab::rec(128, self, v[0], v[1], v[2], a2); return lab::ret32(); }   // result reaches EAX
} // namespace

LAB_TEST(0x0044BA00, 111, ZPICOBJ_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);   // EAX = result of the vf128 call
    const Fn original = (Fn)0x0044BA00;
    lab::MockVT vt;
    vt.set(36, (void*)&Slot36);
    vt.set(128, (void*)&Slot128);
    alignas(16) uint8_t self[0x40], owner[0x60], v[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(v, sizeof v);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, v, sizeof v);                              // v[2] is copied as raw bits, any pattern is fine
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        const bool ordinary = c.rng.below(3) != 0;
        lab::putF(owner, 0x40, ordinary ? c.rng.f(-20.0f, 20.0f) : canonF(c.rng));
        lab::putF(owner, 0x44, ordinary ? c.rng.f(-20.0f, 20.0f) : canonF(c.rng));
        lab::putF(v, 0, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::putF(v, 4, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v, a2); }, [&] { return h2::impl::ZPICOBJ_vf129(self, nullptr, v, a2); });
    }
}
