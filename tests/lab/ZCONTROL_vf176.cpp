// Differential test: ZCONTROL_vf176 (0x004BF5D0) against the original code, with mock vtables for this and the object vf170 returns. EAX is compared on
// every path (the caller's EAX on entry through lab::EaxThunk / 0 for a null vf170 result / the vf182 result).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf176.cpp"

LAB_TEST(0x004BF5D0, 52, ZCONTROL_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BF5D0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtThis, vtObj;
    vtThis.set(180, (void*)&lab::MockVoid<180, uint32_t>::fn);     // result overwritten by the vf170 call
    vtThis.set(170, (void*)&lab::MockPtr<170>::fn);
    vtObj.set(182, (void*)&lab::MockU32<182, const void*, uint32_t>::fn);   // its result reaches EAX
    alignas(16) uint8_t self[0xB0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {nullptr, obj};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x70, 0x20);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf176(self, k); });
    }
}
