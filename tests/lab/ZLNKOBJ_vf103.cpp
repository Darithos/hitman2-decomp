// Differential test: ZLNKOBJ_vf103 (0x0047C5A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x170C holds a manager object `mgr`
// (null in 1/3 of the cases: the original tests it) with a mock vtable (slot 23, 1 stack arg = this). `this` has a mock vtable: slot 181 (1 stack arg, must be 0) and slot 194 (no args).
// Every byte of `this` is random, so the unaligned dwords at +0x71..+0x80 are shuffled with real data; EAX (= the old this+0x71) is compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf103.cpp"

LAB_TEST(0x0047C5A0, 86, ZLNKOBJ_vf103) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047C5A0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t mgr[0x40];
    lab::MockVT selfVt, mgrVt;
    selfVt.set(181, (void*)&lab::MockU32<181, uint32_t>::fn);
    selfVt.set(194, (void*)&lab::MockU32<194>::fn);
    mgrVt.set(23, (void*)&lab::MockU32<23, void*>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(mgr, 0, mgrVt.slot);
        lab::putp(sys.blk, 0x170C, c.rng.below(3) == 0 ? (void*)nullptr : (void*)mgr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf103(self, nullptr); });
    }
}
