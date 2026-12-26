// Differential test: ZActionReloadItem_GetHand (0x004857C0, `mov eax,[ecx+0xC] ; ret`, __thiscall, no argument) against the original code. EAX = the full dword at this+0xC.
#include "lab.h"
#include "../../src/engine/ZActionReloadItem_GetHand.cpp"

LAB_TEST(0x004857C0, 4, ZActionReloadItem_GetHand) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004857C0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionReloadItem_GetHand(self, nullptr); });
    }
}
