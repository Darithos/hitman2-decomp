// Differential test: ZLnkAction_GetActionId (0x00472240, `mov eax,[ecx+4] ; ret`) against the original. Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZLnkAction_GetActionId.cpp"

LAB_TEST(0x00472240, 4, ZLnkAction_GetActionId) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00472240;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLnkAction_GetActionId(self, nullptr); });
    }
}
