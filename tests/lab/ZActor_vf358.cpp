// Differential test: ZActor_vf358 (0x00465FE0) against the original code.
// EAX is compared in full (P / slots null: the entry EAX, passed to the original through an EaxThunk; n <= 0: 0; otherwise the loop index).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZActor_vf358.cpp"

LAB_TEST(0x00465FE0, 96, ZActor_vf358) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00465FE0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x5E0], p[0x20], slots[0x30], recs[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(slots, sizeof slots);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, slots, sizeof slots);
        lab::fill(c.rng, recs, sizeof recs);
        const uint32_t pick = c.rng.below(10);
        if (pick == 0) lab::put32(self, 0x5AD, 0); else lab::putp(self, 0x5AD, p);       // P null
        if (pick == 1) lab::put32(p, 0x10, 0); else lab::putp(p, 0x10, slots);            // slots null
        lab::putp(p, 0x0C, recs);
        int32_t n = (int32_t)c.rng.below(10);                       // 0..9 (slots holds 12)
        if (pick == 2) n = -(int32_t)c.rng.below(3);                // zero / negative count: signed compare returns
        lab::put32(p, 0x08, (uint32_t)n);
        for (int k = 0; k < 12; ++k)                                // zero slots are common so the scan runs a while (or exhausts)
            if (c.rng.below(3) != 0) lab::put32(slots, 4 * k, 0);
        const uint32_t k = c.rng.u32();                             // the caller's EAX at entry
        th.set(k);
        sc.save();
        const uint32_t eo = lab::Orig(c, [&] { return original(self); });
        sc.keepOrig();
        const uint32_t em = h2::impl::ZActor_vf358(self, k);
        c.eq32(eo, em, "EAX at return");
        sc.compare(c, "post-state");
    }
}
