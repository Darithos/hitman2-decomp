// Differential test: ZPlayer_vf338 (0x0045C2D0) against the original code. Global fixture: 0x006AB614 (a float, read with FLD). EAX is compared in full:
// (caller EAX & 0xFFFF0000) | x87 status high byte | AL. The comparand 0x0063B7F0 is a .rdata constant (real in the lab).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZPlayer_vf338.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
}

LAB_TEST(0x0045C2D0, 29, ZPlayer_vf338) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0045C2D0);
    const Fn original = th.as<Fn>();
    const uint32_t konst = lab::get32((const void*)0x0063B7F0, 0);
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006AB614);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        switch (c.rng.below(4)) {                                  // equal / +-0 / special values (NaN ...) / random
            case 0: sc.setG<uint32_t>(0x006AB614, konst); break;
            case 1: sc.setG<uint32_t>(0x006AB614, konst ^ 0x80000000u); break;
            case 2: sc.setG<uint32_t>(0x006AB614, lab::specialF32(c.rng)); break;
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, 0); }, [&] { clearX87Flags(); return h2::impl::ZPlayer_vf338(self, k, 0); });
    }
}
