// Differential test: ZWINDOWS_vf179 (0x004BD360) against the original code: -1.0 (skip), the constant, its negation, NaNs and random bit patterns.
// EAX is compared on every path (the caller's EAX on entry through lab::EaxThunk on the skip path, else the result of the vf142 / vf141 call).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINDOWS_vf179.cpp"

LAB_TEST(0x004BD360, 77, ZWINDOWS_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BD360);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(141, (void*)&lab::MockU32<141>::fn);                    // their results reach EAX
    vt.set(142, (void*)&lab::MockU32<142>::fn);
    const uint32_t K = lab::get32((const void*)0x0063B7F0, 0);
    alignas(16) uint8_t self[0x200], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x68, obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t k = c.rng.below(8);
        static const uint32_t other[] = {0x80000000u, 0x7FC00000u, 0x7FA00000u, 0x3F800000u, 0x00000001u};
        lab::put32(self, 0x1D0, (k <= 1) ? 0xBF800000u : (k <= 3) ? K : (k == 4) ? (K ^ 0x80000000u) : (k == 5) ? other[c.rng.below(5)] : c.rng.u32());
        const uint32_t eax = c.rng.u32();                          // the caller's EAX on entry
        th.set(eax);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf179(self, eax); });
    }
}
