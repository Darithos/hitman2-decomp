// Differential test: ZWINOBJ_vf139 (0x004B9E50) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 holds a manager block whose +0x18 holds
// a mock object with a vtable (slot 65, RET 8, two stack args). The slot-65 mock logs the object, both arguments and the dword at this+0x18 (proves the store happens before the calls) and
// then, depending on the script, changes memory the original RE-READS: this+0x34 (the loop count), this+0x30, sys->0x18A0 (another manager) or the global g_pSysInterface itself (switched to a
// second system block / back). A version that reads any of them only once fails. Early exits: equal low 24 bits (EAX = argument), this+0x30 == 0, this+0x34 == 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf139.cpp"

namespace {
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
uint8_t* g_self = nullptr;
uint8_t* g_mgr1 = nullptr;

void __fastcall M65(void* obj, void*, uint32_t a, uint32_t b) {
    lab::rec(65, obj, a, b, lab::get32(g_self, 0x18));
    const uint32_t sel = lab::ret32() % 8;
    switch (sel) {
        case 1: lab::put32(g_self, 0x34, lab::ret32() % 5); break;                   // the loop bound changes (small, so the loop ends)
        case 2: lab::put32(g_self, 0x30, lab::ret32()); break;                       // the child base pointer changes
        case 3: lab::putp(g_sysA->blk, 0x18A0, g_mgr1); break;                       // sys->0x18A0 changes (sysA)
        case 4: g_sc->globalPtr(0x006A8C64, g_sysB->blk, 0); break;                  // the global pointer itself switches to sysB
        case 5: g_sc->globalPtr(0x006A8C64, g_sysA->blk, 0); break;                  // ... and back
        case 6: lab::put32(g_self, 0x34, 0); break;                                  // the loop ends right away
        default: break;
    }
}
} // namespace

LAB_TEST(0x004B9E50, 113, ZWINOBJ_vf139) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = argument / 0 / the last [this+0x34]
    const Fn original = (Fn)0x004B9E50;
    lab::MockVT vt;
    vt.set(65, (void*)&M65);
    lab::Scene sc;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t mgr0[0x40], mgr1[0x40], mgr2[0x40];
    alignas(16) uint8_t obj0[0x20], obj1[0x20], obj2[0x20];
    lab::SysIf sysA, sysB;
    sc.add(self, sizeof self);
    sc.add(mgr0, sizeof mgr0); sc.add(mgr1, sizeof mgr1); sc.add(mgr2, sizeof mgr2);
    sc.add(obj0, sizeof obj0); sc.add(obj1, sizeof obj1); sc.add(obj2, sizeof obj2);
    sysA.declare(sc);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    g_sc = &sc; g_sysA = &sysA; g_sysB = &sysB; g_self = self; g_mgr1 = mgr1;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr0, sizeof mgr0); lab::fill(c.rng, mgr1, sizeof mgr1); lab::fill(c.rng, mgr2, sizeof mgr2);
        lab::fill(c.rng, obj0, sizeof obj0); lab::fill(c.rng, obj1, sizeof obj1); lab::fill(c.rng, obj2, sizeof obj2);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp(obj0, 0, vt.slot); lab::putp(obj1, 0, vt.slot); lab::putp(obj2, 0, vt.slot);
        lab::putp(mgr0, 0x18, obj0); lab::putp(mgr1, 0x18, obj1); lab::putp(mgr2, 0x18, obj2);
        lab::putp(sysA.blk, 0x18A0, mgr0);
        lab::putp(sysB.blk, 0x18A0, mgr2);
        sc.globalPtr(0x006A8C64, sysA.blk, 0);                                  // the mock may have switched it in the previous iteration
        const uint32_t kind = c.rng.below(8);
        if (kind == 0) lab::put32(self, 0x30, 0);                               // no children
        else lab::put32(self, 0x30, c.rng.u32());
        if (kind == 1) lab::put32(self, 0x34, 0);                               // empty child list
        else lab::put32(self, 0x34, 1 + c.rng.below(4));
        uint32_t arg = c.rng.u32();
        if (c.rng.below(4) == 0) arg = lab::get32(self, 0x18) ^ (c.rng.u32() & 0xFF000000u);   // same low 24 bits: early exit
        else if (c.rng.below(6) == 0) arg = lab::get32(self, 0x18) ^ (1u << c.rng.below(24));  // one low bit differs
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZWINOBJ_vf139(self, nullptr, arg); });
    }
    sc.globalPtr(0x006A8C64, sysA.blk, 0);
}
