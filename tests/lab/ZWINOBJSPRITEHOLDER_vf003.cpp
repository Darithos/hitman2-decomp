// Differential test: ZWINOBJSPRITEHOLDER_vf003 (0x005ADF70) against the original code, over scripted chains of 0..5 nodes. EAX is compared on every path
// (the caller's EAX on entry through lab::EaxThunk for an empty list, else the result of the last vf25 call).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf003.cpp"

LAB_TEST(0x005ADF70, 43, ZWINOBJSPRITEHOLDER_vf003) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005ADF70);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(25, (void*)&lab::MockU32<25, void*>::fn);               // its result reaches EAX
    alignas(16) uint8_t self[0x40], node[5][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(self, 0, vt.slot);
        const uint32_t len = c.rng.below(6);                       // 0..5 nodes
        for (uint32_t k = 0; k < 5; ++k) lab::putp(node[k], 4, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        lab::putp(self, 0x4, (len == 0) ? nullptr : (void*)node[0]);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf003(self, k); });
    }
}
