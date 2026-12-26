// Differential test: ZBoneModifyBase::ResetBlendBones (0x006138E0), __thiscall RET 4 (lnk). geom = [lnk+8]; word [geom+0x5A] == 0 -> EAX = geom. Else GetDrawEntry (0x00618C80, __thiscall RET 4,
// mocked at site 0x00613906, ECX = [[sys+0x170C]+0xB1], arg = geom) returns 0 / an entry; entry+0x18 = 0 / the table; the loop zeroes the dword at +0x1C of n (= dword at this+9, unaligned,
// 0..6, 0 included) 0x24-byte entries starting at table + n*0x30 + 0x1C. EAX = geom / 0 / the call result / the walking pointer (full EAX compared). Global g_pSysInterface (sysif.h): the
// chain [[0x006643D8]] -> sys, [sys+0x170C] -> object whose +0xB1 holds the draw-manager pointer (given a distinct fixture pointer so a wrong receiver shows in the log).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoneModifyBase_ResetBlendBones.cpp"

LAB_TEST(0x006138E0, 101, ZBoneModifyBase_ResetBlendBones) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x006138E0;
    lab::CallMocks cm;
    cm.mock(0x00618C80, (void*)&lab::MockPtr<0x00618C80, void*>::fn);
    cm.sites({0x00613906});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lnk[0x20];
    alignas(16) uint8_t geom[0x80];
    alignas(16) uint8_t entA[0x40];
    alignas(16) uint8_t entB[0x40];
    alignas(16) uint8_t tab[0x300];
    alignas(16) uint8_t dbg[0x100];                 // [sys+0x170C]; its +0xB1 holds the draw-manager pointer
    alignas(16) uint8_t mgr[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lnk, sizeof lnk);
    sc.add(geom, sizeof geom);
    sc.add(entA, sizeof entA);
    sc.add(entB, sizeof entB);
    sc.add(tab, sizeof tab);
    sc.add(dbg, sizeof dbg);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, entA, entB};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lnk, sizeof lnk);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, entA, sizeof entA);
        lab::fill(c.rng, entB, sizeof entB);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, dbg, sizeof dbg);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(lnk, 8, geom);
        if (c.rng.below(4) == 0) { const uint16_t z = 0; memcpy(geom + 0x5A, &z, 2); }
        else { const uint16_t v = (uint16_t)(1 + c.rng.below(0xFFFF)); memcpy(geom + 0x5A, &v, 2); }
        lab::putp(sys.blk, 0x170C, dbg);
        lab::putp(dbg, 0xB1, mgr);
        // the entries: +0x18 = the table (or 0 for entB half of the time, entA mostly the table)
        lab::putp(entA, 0x18, c.rng.below(5) == 0 ? nullptr : (void*)tab);
        lab::putp(entB, 0x18, c.rng.below(2) == 0 ? nullptr : (void*)tab);
        lab::put32(self, 9, c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(6));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lnk); }, [&] { return h2::impl::ZBoneModifyBase_ResetBlendBones(self, nullptr, lnk); });
    }
}
