// Differential test: ZWINDOWS_vf202 (0x004BD030) against the original code, with a mock vtable on the old object.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINDOWS_vf202.cpp"

LAB_TEST(0x004BD030, 51, ZWINDOWS_vf202) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);   // EAX = vf127 result, or the caller's EAX when there is no old object
    lab::EaxThunk th(0x004BD030);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x200], old[0x40], other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(old, sizeof old);
    sc.add(other, sizeof other);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, old, sizeof old);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0x1D4, (c.rng.below(3) == 0) ? nullptr : old);
        lab::putp(old, 0, vt.slot);
        void* obj = (c.rng.below(3) == 0) ? nullptr : (void*)other;
        const uint32_t k = c.rng.u32();                            // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZWINDOWS_vf202(self, k, obj); });
    }
}
