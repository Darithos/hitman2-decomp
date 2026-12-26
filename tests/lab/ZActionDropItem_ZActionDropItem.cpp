// Differential test: ZActionDropItem_ZActionDropItem (0x004852E0, constructor, __thiscall, five stack arguments, RET 0x14) against the original code. No calls, no globals.
// The object block is compared after the run (the five fields and the vtable); EAX = this is compared in full. The caller's ECX and EDX are not inputs beyond `this`.
#include "lab.h"
#include "../../src/engine/ZActionDropItem_ZActionDropItem.cpp"

LAB_TEST(0x004852E0, 46, ZActionDropItem_ZActionDropItem) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004852E0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::ZActionDropItem_ZActionDropItem(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
