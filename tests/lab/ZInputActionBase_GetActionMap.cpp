// Differential test: ZInputActionBase_GetActionMap (0x00409AE0) against the original code. No calls: the parent chain [this+0xC] -> {type 3 | type 1 -> [+0xC]} is built from
// mock blocks, the branch fields (null parent, type 3 / 1 / other, null owner) are set to boundary values; the FULL EAX is compared.
#include "lab.h"
#include "../../src/engine/ZInputActionBase_GetActionMap.cpp"

LAB_TEST(0x00409AE0, 37, ZInputActionBase_GetActionMap) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00409AE0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t parent[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        lab::putp(self, 0xC, c.rng.below(6) == 0 ? nullptr : (const void*)parent);
        static const uint32_t kType[4] = {3, 1, 0, 2};
        lab::put32(parent, 0, c.rng.below(5) == 0 ? c.rng.u32() : kType[c.rng.below(4)]);
        lab::put32(parent, 0xC, c.rng.below(4) == 0 ? 0u : c.rng.u32());                  // the owner is never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZInputActionBase_GetActionMap(self, nullptr); });
    }
}
