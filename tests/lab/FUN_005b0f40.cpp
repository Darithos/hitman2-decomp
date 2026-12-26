// Differential test: FUN_005b0f40 (0x005B0F40) against the original code. __thiscall, RET 4; the virtual slot 39 (this->vf39(a1, 2), target 0x005B0F60 = RET 8) is mocked and
// returns a full random EAX; the log holds the slot, this and both arguments, EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b0f40.cpp"

LAB_TEST(0x005B0F40, 18, FUN_005b0f40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B0F40;
    lab::MockVT vt;
    vt.set(39, (void*)&lab::MockU32<39, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005b0f40(self, nullptr, a); });
    }
}
