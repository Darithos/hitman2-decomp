// Differential test: ZItem_vf188 (0x004745A0) against the original code, with mock vtables for the two virtual calls.
#include "lab.h"
#include "../../src/items/ZItem_vf188.cpp"

LAB_TEST(0x004745A0, 47, ZItem_vf188) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    const Fn original = (Fn)0x004745A0;
    lab::MockVT vtSelf, vtOther;
    vtSelf.set(183, (void*)&lab::MockU32<183>::fn);
    vtOther.set(32, (void*)&lab::MockU32<32, uint32_t, uint32_t, uint32_t>::fn);   // (a1, float bits, 0): the log records the raw bits
    alignas(16) uint8_t self[0x80], other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x74, other);
        lab::putp(other, 0, vtOther.slot);
        const uint32_t a1 = c.rng.u32();
        const int32_t a2 = c.rng.coin() ? (int32_t)c.rng.below(5000) - 2500 : (int32_t)c.rng.u32() >> (int)c.rng.below(32);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZItem_vf188(self, nullptr, a1, a2); });
    }
}
