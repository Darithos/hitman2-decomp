// Differential test: FUN_005ecde0 (0x005ECDE0): sys = g_pSysInterface (via the .rdata cell 0x006643D8); o = [sys+0x170C]; EAX = o ? [o+0x128] : [sys+0x7D8]. Global fixture lab::SysIf
// (sysif.h); the object `o` is a separate mock block (non-null about two thirds of the time, null otherwise). Both fields hold random dwords, the full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005ecde0.cpp"

LAB_TEST(0x005ECDE0, 31, FUN_005ecde0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ECDE0;
    alignas(16) uint8_t dummy[0x10];
    alignas(16) uint8_t o[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(sys.blk, 0x170C, 0);
        else lab::putp(sys.blk, 0x170C, o);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005ecde0(dummy, nullptr); });
    }
}
