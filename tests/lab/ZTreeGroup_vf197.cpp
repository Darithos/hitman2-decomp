// Differential test: ZTreeGroup_vf197 (0x00456F50) against the original code, with five child objects at the unaligned fields.
// EAX is compared in full (all fields null: the entry EAX, passed to the original through an EaxThunk; else the result of the last vf10 call).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZTreeGroup_vf197.cpp"

LAB_TEST(0x00456F50, 44, ZTreeGroup_vf197) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00456F50);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(10, (void*)&lab::MockU32<10, uint32_t>::fn);
    alignas(16) uint8_t self[0x90], child[5][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        for (int k = 0; k < 5; ++k) {
            lab::putp(child[k], 0, vt.slot);
            lab::putp(self, 0x5D + 4 * k, (c.rng.below(3) == 0) ? nullptr : child[k]);   // the fields are not 4-byte aligned
        }
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTreeGroup_vf197(self, k); });
    }
}
