// Differential test: ZLNKWHANDS_vf318 (0x00484910) against the original code.
// EAX is compared in full: (caller's EAX & 0xFFFFFF00) | the argument's low byte (mov al,[esp+4]); the caller's EAX is supplied through lab::EaxThunk.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKWHANDS_vf318.cpp"

LAB_TEST(0x00484910, 28, ZLNKWHANDS_vf318) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00484910);
    const Fn original = th.as<Fn>();
    lab::Twin<0x3F0> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(4)) {                                  // only the low byte counts
            case 0: arg &= ~0xFFu; break;
            case 1: arg = (arg & ~0xFFu) | 1; break;
            case 2: arg = (arg | 0xFFFFFF00u) & ~0xFFu; break;
            default: break;
        }
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, arg); });
        const uint32_t rm = h2::impl::ZLNKWHANDS_vf318(t.b, k, arg);
        c.eq32(ro, rm, "EAX ((entry EAX & 0xFFFFFF00) | arg low byte)");
        c.same(t, "post-state");
    }
}
