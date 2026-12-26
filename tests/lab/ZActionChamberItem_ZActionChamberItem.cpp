// Differential test: ZActionChamberItem_ZActionChamberItem (0x00485C10, __thiscall constructor, 9 stack arguments, RET 0x24) against the original code. Two different `this` blocks;
// EAX = this is compared in full, and the post-state of both blocks (field stores incl. the swapped +0x18/+0x1C, zeroed +0x28/+0x2C, vtable dword).
#include "lab.h"
#include "../../src/engine/ZActionChamberItem_ZActionChamberItem.cpp"

LAB_TEST(0x00485C10, 82, ZActionChamberItem_ZActionChamberItem) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00485C10;
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t a[9];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); },
                  [&] { return h2::impl::ZActionChamberItem_ZActionChamberItem(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); });
    }
}
