// Differential test: CMenuWindow_SetFadeOutGroup (0x0054C7C0) against the original code: two dword stores (this+0x72 = a1, this+0x76 = 1.0f) and EAX = a1 compared in full.
#include "lab.h"
#include "../../src/ui/CMenuWindow_SetFadeOutGroup.cpp"

LAB_TEST(0x0054C7C0, 17, CMenuWindow_SetFadeOutGroup) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0054C7C0;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CMenuWindow_SetFadeOutGroup(self, nullptr, a1); });
    }
}
