// Differential test: ZActor_vf252 (0x0046AC80) against the original code (only AL of the result is compared); the helper at 0x00471FA0 runs as original code in both versions.
#include "lab.h"
#include "../../src/player/ZActor_vf252.cpp"

namespace {
int32_t __fastcall Slot346(void* self, void*) { lab::rec(346, self); return (int32_t)(lab::ret32() % 4); }   // 0..3: 2 about a quarter of the time
} // namespace

LAB_TEST(0x0046AC80, 60, ZActor_vf252) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046AC80;
    lab::MockVT vt;
    vt.set(346, (void*)&Slot346);
    const uint32_t K2b = lab::get32((const void*)0x0063B7E8, 0), K3b = lab::get32((const void*)0x00648100, 0);
    float K2, K3;
    memcpy(&K2, &K2b, 4);
    memcpy(&K3, &K3b, 4);
    alignas(16) uint8_t self[0x690], owner[0x60], obj2[0x270];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(obj2, sizeof obj2);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        lab::putp(self, 0x6C, obj2);
        if (c.rng.below(8) == 0) lab::put32(self, 0x13B, 0);                // helper conditions (mostly satisfied so that vf346 is reached)
        if (c.rng.below(8) == 0) lab::put32(self, 0x143, 0);
        if (c.rng.below(8) != 0) lab::put32(owner, 0x3C, lab::get32(owner, 0x3C) | 0x1000u); else lab::put32(owner, 0x3C, lab::get32(owner, 0x3C) & ~0x1000u);
        const uint32_t m3 = c.rng.below(4);
        lab::putF(obj2, 0x25B, (m3 == 0) ? K3 : (m3 == 1) ? K3 - 1.0f : c.rng.f(-5.0f, 5.0f));   // unaligned; <= K3 makes the helper succeed
        const uint32_t m = c.rng.below(7);
        uint32_t vb;
        float v;
        switch (m) {
            case 0: v = K2; break;
            case 1: v = K2 - 0.25f; break;
            case 2: v = K2 + 0.25f; break;
            case 3: vb = 0x7FC00000u; memcpy(&v, &vb, 4); break;
            case 4: vb = 0x7FA00000u; memcpy(&v, &vb, 4); break;
            default: v = c.rng.f(-3.0f, 4.0f); break;
        }
        memcpy(&vb, &v, 4);
        lab::put32(self, 0x686, vb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZActor_vf252(self, nullptr); }, 0xFFu);
    }
}
