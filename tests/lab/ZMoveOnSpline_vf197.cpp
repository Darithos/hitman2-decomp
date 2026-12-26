// Differential test: ZMoveOnSpline_vf197 (0x005934B0) against the original code. Global fixture: g_pSysInterface (sysif.h); the test drives both branches by
// setting the dword at sysif+0x189C to 0 or to a non-zero value. The result is the dword at this+0xEA (or 0).
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf197.cpp"

LAB_TEST(0x005934B0, 25, ZMoveOnSpline_vf197) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005934B0;
    alignas(16) uint8_t self[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(sys.blk, 0x189C, 0u);                 // the null branch
        else lab::put32(sys.blk, 0x189C, c.rng.u32() | 1u);                       // the non-null branch
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf197(self, nullptr); });
    }
}
