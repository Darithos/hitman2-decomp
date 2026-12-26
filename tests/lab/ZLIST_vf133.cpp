// Differential test: ZLIST_vf133 (0x004453F0) against the original code, with a mock vtable on the helper at this->0x1C.
// EAX is compared in full (this->0x1C null: the entry EAX, passed to the original through an EaxThunk; vf16 / vf5 / vf0 results otherwise).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZLIST_vf133.cpp"

LAB_TEST(0x004453F0, 60, ZLIST_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004453F0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vt.set(5, (void*)&lab::MockZ<5>::fn);
    vt.set(16, (void*)&lab::MockBool<16, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], helper[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, vt.slot);
        lab::putp(self, 0x1C, (c.rng.below(5) == 0) ? nullptr : helper);
        const uint32_t v = c.rng.u32();
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZLIST_vf133(self, k, v); });
    }
}
