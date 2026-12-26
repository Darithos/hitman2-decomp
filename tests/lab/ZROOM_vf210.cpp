// Differential test: ZROOM_vf210 (0x0044EB30) against the original code, with a mock vtable on the object at this->0x9B.
// EAX is compared in full (this->0x9B null: the entry EAX, passed to the original through an EaxThunk; vf10 / vf15 results otherwise).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZROOM_vf210.cpp"

LAB_TEST(0x0044EB30, 45, ZROOM_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0044EB30);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(10, (void*)&lab::MockZ<10, uint32_t>::fn);
    vt.set(15, (void*)&lab::MockU32<15, uint32_t>::fn);
    alignas(16) uint8_t self[0xB0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x9B, (c.rng.below(4) == 0) ? nullptr : obj);       // the field is not 4-byte aligned
        const uint32_t a = c.rng.u32();
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZROOM_vf210(self, k, a); });
    }
}
