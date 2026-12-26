// Differential test: ZWINOBJ_vf130 (0x004BAB00) against the original code, with a mock vtable on the target whose slot 95 sometimes changes the element count.
#include "lab.h"
#include "../../src/ui/ZWINOBJ_vf130.cpp"

namespace {
uint8_t* g_self = nullptr;
// slot 95 of the target: sometimes rewrites this's element count (0..4), so the loop bound visibly has to be re-read
void __fastcall Slot95(void* self, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d, uint32_t e, const void* p) {
    lab::rec(95, self, a, b, c2, d, e, p);
    if ((lab::ret32() & 3) == 0) lab::put32(g_self, 0x38, lab::ret32() % 5);
}
} // namespace

LAB_TEST(0x004BAB00, 78, ZWINOBJ_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);   // EAX = the last value read of this->0x38
    const Fn original = (Fn)0x004BAB00;
    lab::MockVT vt;
    vt.set(95, (void*)&Slot95);
    alignas(16) uint8_t self[0x50], target[0x40], arrA[0x20], arrB[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::putp(target, 0, vt.slot);
        lab::putp(self, 0x3C, arrA);
        lab::putp(self, 0x40, arrB);
        lab::put32(self, 0x38, c.rng.below(5));                    // 0..4 elements
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target, a2, a3, a4, a5); }, [&] { return h2::impl::ZWINOBJ_vf130(self, nullptr, target, a2, a3, a4, a5); });
    }
}
