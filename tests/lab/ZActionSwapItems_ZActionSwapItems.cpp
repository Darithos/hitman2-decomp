// Differential test: ZActionSwapItems::ZActionSwapItems (0x00485460, thiscall constructor, RET 0x10, four arguments) against the original. EAX = this (full compare); the whole object is
// compared afterwards (five stores, [this+8] cleared, vtable pointer).
#include "lab.h"
#include "../../src/engine/ZActionSwapItems_ZActionSwapItems.cpp"

LAB_TEST(0x00485460, 46, ZActionSwapItems_ZActionSwapItems) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00485460;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZActionSwapItems_ZActionSwapItems(self, nullptr, a1, a2, a3, a4); });
    }
}
