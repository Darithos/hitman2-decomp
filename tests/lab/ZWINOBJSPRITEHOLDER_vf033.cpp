// Differential test: ZWINOBJSPRITEHOLDER_vf033 (0x005AEF80) against the original code, with an optional object at this->0x24 and chains of 0..5 nodes. EAX is
// compared on every path (the caller's EAX on entry through lab::EaxThunk, the vf0(1) result, the last vf25 result).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf033.cpp"

LAB_TEST(0x005AEF80, 63, ZWINOBJSPRITEHOLDER_vf033) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AEF80);
    const Fn original = th.as<Fn>();
    lab::MockVT vtThis, vtObj;
    vtThis.set(25, (void*)&lab::MockU32<25, void*>::fn);           // its result reaches EAX
    vtObj.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);           // ditto (empty list)
    alignas(16) uint8_t self[0x40], obj[0x40], node[5][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(node, sizeof node);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(self, 0x24, (c.rng.below(3) == 0) ? nullptr : obj);
        const uint32_t len = c.rng.below(6);
        for (uint32_t k = 0; k < 5; ++k) lab::putp(node[k], 4, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        lab::putp(self, 0x4, (len == 0) ? nullptr : (void*)node[0]);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf033(self, k); });
    }
}
