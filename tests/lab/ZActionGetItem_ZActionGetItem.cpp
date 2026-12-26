// Differential test: ZActionGetItem_ZActionGetItem (0x00484B10, constructor, five stack arguments, RET 0x14) against the original code: the five arguments land at +4, +0xC, +0x10,
// +0x14, +0x18 (all distinct random values so a swapped pair shows), +8 is cleared, the vtable pointer 0x64B364 is stored at +0, EAX = this. EAX is compared in full, the object after the call.
#include "lab.h"
#include "../../src/engine/ZActionGetItem_ZActionGetItem.cpp"

LAB_TEST(0x00484B10, 53, ZActionGetItem_ZActionGetItem) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00484B10;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZActionGetItem_ZActionGetItem(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
