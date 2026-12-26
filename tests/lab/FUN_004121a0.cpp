// Differential test: FUN_004121a0 (0x004121A0) against the original (__thiscall, plain RET). When byte this+0x6E is non-zero: sys+0x7F0 = K1 / sys[+0x40] and the global float
// 0x006A5AD0 = (int)sys[+0x38] * K2 (x87: FLD/FDIVR/FSTP and FILD/FMUL/FSTP at the live precision control), EAX = the pointer g_pSysInterface (re-read). When the byte is zero only AL
// (= 0) is written: EAX = the CALLER's EAX with AL cleared (lab::EaxThunk K = `entryEax`). The divisor/dividend floats are driven through special patterns (zeros, NaNs incl.
// signalling, infinities, denormals) and the int through boundary values. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004121a0.cpp"

LAB_TEST(0x004121A0, 48, FUN_004121a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004121A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.global(0x006A5AD0, 4);
    static const uint32_t ints[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x00FFFFFFu, 0x01000001u, 0x40000000u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        self[0x6E] = (c.rng.below(4) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::put32(sys.blk, 0x40, lab::specialF32(c.rng));
        lab::put32(sys.blk, 0x38, (c.rng.below(3) == 0) ? c.rng.u32() : ints[c.rng.below(sizeof ints / sizeof ints[0])]);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004121a0(self, k); });
    }
}
