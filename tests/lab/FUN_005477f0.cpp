// Differential test: FUN_005477f0 (0x005477F0, __thiscall, no stack argument, plain RET) against the original code. Global g_pSysInterface (0x006A8C64) through the sysif fixture (read three
// times by the original, so the pointer is re-read, never cached). Chain this[0x5F] -> pblk, pblk[8] -> qblk (three dwords copied to this+0x14..0x1C, the last one is EAX). Two layouts: `this` is a
// separate block (this+8 != sys+0x28: the dword is copied) and `this` lies INSIDE the system block at sys+0x20 (this+8 == sys+0x28: the copy is skipped; the other stores overlap the sys block
// and still compare). The skip of the first store (this+4 == address of the pushed ECX slot) is dead: a stack address never equals this+4 of a heap/data object. EAX compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005477f0.cpp"

LAB_TEST(0x005477F0, 92, FUN_005477f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005477F0;
    alignas(16) uint8_t selfB[0x100];
    alignas(16) uint8_t pblk[0x20];
    alignas(16) uint8_t qblk[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(selfB, sizeof selfB);
    sc.add(pblk, sizeof pblk);
    sc.add(qblk, sizeof qblk);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, selfB, sizeof selfB);
        lab::fill(c.rng, pblk, sizeof pblk);
        lab::fill(c.rng, qblk, sizeof qblk);
        sys.fill(c.rng);
        uint8_t* self = selfB;
        if (i % 3 == 0) self = sys.blk + 0x20;                          // alias: this+8 == sys+0x28
        lab::putp(self, 0x5F, pblk);                                    // unaligned pointer field
        lab::putp(pblk, 8, qblk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005477f0(self, nullptr); });
    }
}
