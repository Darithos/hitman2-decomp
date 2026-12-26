// Differential test: FUN_00598590 (0x00598590, one stack argument, RET 4) against the original code: this[0] = a1 ; t = ftol([this+0x34] * 1024.0f) (the real CRT helper 0x005A145C runs on
// both sides: pure, no globals) ; this[4] = 0 ; this[0x10] = (float)(g_pSysInterface[0x38] - t) * (1/1024). EAX = the helper's result t. Global: g_pSysInterface 0x006A8C64 (the ready-made
// lab::SysIf fixture; field +0x38 random). The float field covers small values (in int range), huge ones, NaNs and infinities (the helper then returns 0x80000000). FNLAB_PC 24/53.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00598590.cpp"

LAB_TEST(0x00598590, 62, FUN_00598590) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00598590;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    lab::SysIf sys;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        uint32_t fv;
        switch (c.rng.below(6)) {
            case 0: fv = lab::specialF32(c.rng); break;
            case 1: { const float f = c.rng.f(-3.0e6f, 3.0e6f); memcpy(&fv, &f, 4); break; }       // x1024 stays within int range
            case 2: { const float f = c.rng.f(-3.0f, 3.0f); memcpy(&fv, &f, 4); break; }
            case 3: { const float f = c.rng.f(-1.0e8f, 1.0e8f); memcpy(&fv, &f, 4); break; }       // beyond int range after x1024
            default: { const float f = c.rng.f(-300.0f, 300.0f); memcpy(&fv, &f, 4); break; }
        }
        lab::put32(self, 0x34, fv);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x38, (uint32_t)((int)c.rng.below(2000001) - 1000000));
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00598590(self, nullptr, a1); });
    }
}
