// Differential test: ZCONTROL_vf184 (0x004BFB10) against the original code, with a mock vtable for slots 189 and 180.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf184.cpp"

LAB_TEST(0x004BFB10, 45, ZCONTROL_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // EAX = result of the last vf180 call, or the caller's EAX on the early exit
    lab::EaxThunk th(0x004BFB10);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(189, (void*)&lab::MockVoid<189>::fn);                  // result dropped
    vt.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);         // the last call's result reaches EAX (the first one is dropped)
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x70, 0x20);
        const uint32_t unused = c.rng.u32();
        const uint32_t k = c.rng.u32();                            // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::ZCONTROL_vf184(self, k, unused); });
    }
}
