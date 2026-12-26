// Differential test: ZCAMERA_vf141 (0x00435430) against the original code. The caller's EAX (entryEax) is set per case through lab::EaxThunk, so the partial
// `mov al,..` return (bits 8..31 = the caller's EAX) is compared too. Global fixture: 0x006A8C64 (SysIf) with the camera pointer at +0x170C (null in a quarter of the cases).
#include "lab.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf141.cpp"

LAB_TEST(0x00435430, 38, ZCAMERA_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00435430);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80], cam[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cam, sizeof cam);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cam, sizeof cam);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, (i % 4 == 0) ? nullptr : (const void*)cam);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCAMERA_vf141(self, k); });
    }
}
