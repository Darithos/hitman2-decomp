// Differential test: ZCAMERA_vf131 (0x00430570) against the original code.
// EAX is compared in full: the argument's bits on the store path, (caller's EAX & 0xFFFF0000) | x87 status word (fnstsw ax) on the equal path.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZCAMERA_vf131.cpp"

namespace {
// fnclex: clear the sticky x87 exception bits (inline asm is not allowed inside a lambda)
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
} // namespace

LAB_TEST(0x00430570, 28, ZCAMERA_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00430570);
    const Fn original = th.as<Fn>();
    lab::Twin<0x60> t;
    for (int i = 0; i < 8000; ++i) {
        t.fill(c.rng);
        const uint32_t oldBits = (c.rng.below(3) == 0) ? lab::specialF32(c.rng) : c.rng.u32();
        t.set32(0x5C, oldBits);
        uint32_t arg;
        switch (c.rng.below(4)) {                                  // equal / +0 vs -0 / NaN involved / different
            case 0: arg = oldBits; break;
            case 1: arg = oldBits ^ 0x80000000u; break;
            case 2: arg = lab::specialF32(c.rng); break;
            default: arg = c.rng.u32(); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t ro = lab::Orig(c, [&] { clearX87Flags(); return original(t.a, arg); });
        clearX87Flags();
        const uint32_t rm = h2::impl::ZCAMERA_vf131(t.b, k, arg);
        c.eq32(ro, rm, "EAX (arg bits / entry EAX + x87 status)");
        c.same(t, "post-state");
    }
}
