// Differential test: ZCAMERA_vf132 (0x00430590) against the original code.
// EAX is compared in full: store path -> the new dword at +0x44 (old flags | 2); equal path -> (entry EAX & 0xFFFF0000) | the live x87 status word. The original
// is called through an EaxThunk with a random entry EAX, and the sticky x87 exception bits are cleared (FNCLEX) right before each call so they start equal.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZCAMERA_vf132.cpp"

namespace {
void clearX87() { __asm { fnclex } }          // clear the sticky x87 exception bits (a lambda cannot hold inline asm)
} // namespace

LAB_TEST(0x00430590, 40, ZCAMERA_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00430590);
    const Fn original = th.as<Fn>();
    lab::Twin<0x60> t;
    for (int i = 0; i < 8000; ++i) {
        t.fill(c.rng);
        uint32_t arg = (c.rng.below(4) == 0) ? lab::specialF32(c.rng) : lab::specialF32(c.rng) * 0 + (uint32_t)0;
        float deg = c.rng.f(-720.0f, 720.0f);
        if (c.rng.below(4) != 0) std::memcpy(&arg, &deg, 4);
        float k;
        const uint32_t kBits = 0x3C8EFA35u;
        std::memcpy(&k, &kBits, 4);
        float a;
        std::memcpy(&a, &arg, 4);
        switch (c.rng.below(4)) {                                  // old value: the product exactly rounded to float (equal case), or something else
            case 0: t.setF(0x58, (float)((double)a * (double)k)); break;
            case 1: t.setF(0x58, a * k); break;                    // float product: equal for some, off by an ulp for others
            case 2: t.set32(0x58, lab::specialF32(c.rng)); break;
            default: break;
        }
        const uint32_t eaxIn = c.rng.u32();                        // the caller's EAX at entry
        th.set(eaxIn);
        const uint32_t eo = lab::Orig(c, [&] { clearX87(); return original(t.a, arg); });
        clearX87();
        const uint32_t em = h2::impl::ZCAMERA_vf132(t.b, eaxIn, arg);
        c.eq32(eo, em, "EAX at return");
        c.same(t, "post-state");
    }
}
