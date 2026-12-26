// Differential test: ZCAMERA_vf129 (0x00430540) against the original code.
// EAX is compared in full: store path -> the argument's bits; equal path -> (entry EAX & 0xFFFF0000) | the live x87 status word. The original is called
// through an EaxThunk with a random entry EAX, and the sticky x87 exception bits are cleared (FNCLEX) right before each call so they start equal.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZCAMERA_vf129.cpp"

namespace {
void clearX87() { __asm { fnclex } }          // clear the sticky x87 exception bits (a lambda cannot hold inline asm)
} // namespace

LAB_TEST(0x00430540, 28, ZCAMERA_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00430540);
    const Fn original = th.as<Fn>();
    lab::Twin<0x68> t;
    for (int i = 0; i < 8000; ++i) {
        t.fill(c.rng);
        const uint32_t oldBits = (c.rng.below(3) == 0) ? lab::specialF32(c.rng) : c.rng.u32();
        t.set32(0x64, oldBits);
        uint32_t arg;
        switch (c.rng.below(4)) {                                  // equal / +0 vs -0 / NaN involved / different
            case 0: arg = oldBits; break;
            case 1: arg = oldBits ^ 0x80000000u; break;
            case 2: arg = lab::specialF32(c.rng); break;
            default: arg = c.rng.u32(); break;
        }
        const uint32_t k = c.rng.u32();                            // the caller's EAX at entry
        th.set(k);
        const uint32_t eo = lab::Orig(c, [&] { clearX87(); return original(t.a, arg); });
        clearX87();
        const uint32_t em = h2::impl::ZCAMERA_vf129(t.b, k, arg);
        c.eq32(eo, em, "EAX at return");
        c.same(t, "post-state");
    }
}
