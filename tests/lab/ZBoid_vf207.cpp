// Differential test: ZBoid_vf207 (0x004F7190) against the original code, with mocks that fill and log the two stack buffers.
#include "lab.h"
#include "../../src/engine/ZBoid_vf207.cpp"

namespace {
// slot 33 fills both caller buffers; slot 32 logs them by value (B must still hold what slot 33 wrote, A the three arguments) and sometimes rewrites A
void __fastcall Slot33(void* self, void*, uint32_t* b, uint32_t* a) {
    lab::rec(33, self);
    for (int k = 0; k < 9; ++k) b[k] = lab::ret32();
    for (int k = 0; k < 3; ++k) a[k] = lab::ret32();
}
void __fastcall Slot32(void* self, void*, const uint32_t* b, uint32_t* a) {
    lab::rec(32, self, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], a[0], a[1], a[2]);
    if (lab::ret32() & 1) for (int k = 0; k < 3; ++k) a[k] = lab::ret32();
}
} // namespace

LAB_TEST(0x004F7190, 115, ZBoid_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // EAX = A[0] as left by vf32 (the value stored at +0x137)
    const Fn original = (Fn)0x004F7190;
    lab::MockVT vt;
    vt.set(33, (void*)&Slot33);
    vt.set(32, (void*)&Slot32);
    alignas(16) uint8_t self[0x150], h[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(h, sizeof h);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, h, sizeof h);
        lab::putp(h, 0, vt.slot);
        lab::putp(self, 0x12B, h);                                  // the sub-object pointer is unaligned
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZBoid_vf207(self, nullptr, a1, a2, a3); });
    }
}
