// Differential test: ZActionPushButton_ZActionPushButton (0x00484CF0, constructor, __thiscall, five stack arguments, RET 0x14) against the original code. No call is made: the five
// arguments land in this+4, +8, +0xC, +0x10, +0x14 and the vtable dword in +0; EAX = this is compared in full, the object block afterwards (the bytes +0x18.. must stay untouched).
#include "lab.h"
#include "../../src/engine/ZActionPushButton_ZActionPushButton.cpp"

LAB_TEST(0x00484CF0, 46, ZActionPushButton_ZActionPushButton) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00484CF0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZActionPushButton_ZActionPushButton(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
