// Differential test: ZActionPickupItem_ZActionPickupItem (0x004851B0, __thiscall, four stack arguments, RET 0x10) against the original code. No calls. The object block is random before each run;
// the four fields and the vtable word are compared through the post-state, EAX = this is compared in full. The four arguments are random 32-bit values (including zero and all-ones).
#include "lab.h"
#include "../../src/engine/ZActionPickupItem_ZActionPickupItem.cpp"

LAB_TEST(0x004851B0, 39, ZActionPickupItem_ZActionPickupItem) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004851B0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a[4] = {c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32()};
        if (i % 7 == 0) a[c.rng.u32() % 4] = 0;
        if (i % 11 == 0) a[c.rng.u32() % 4] = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3]); }, [&] { return h2::impl::ZActionPickupItem_ZActionPickupItem(self, nullptr, a[0], a[1], a[2], a[3]); });
    }
}
