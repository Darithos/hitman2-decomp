// Differential test: ZGROUP_vf148 (0x0043F2F0) against the original code, with a mock vtable on the helper object at this->0x44.
// EAX is compared in full (this->0x44 null: the entry EAX, passed to the original through an EaxThunk; vf5 / vf0 results otherwise).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZGROUP_vf148.cpp"

LAB_TEST(0x0043F2F0, 56, ZGROUP_vf148) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0043F2F0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vt.set(5, (void*)&lab::MockZ<5>::fn);
    vt.set(15, (void*)&lab::MockVoid<15, uint32_t>::fn);
    alignas(16) uint8_t self[0x60], helper[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, vt.slot);
        lab::putp(self, 0x44, (c.rng.below(5) == 0) ? nullptr : helper);
        const uint32_t a = c.rng.u32();
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZGROUP_vf148(self, k, a); });
    }
}
