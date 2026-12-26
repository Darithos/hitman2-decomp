// Differential test: ZWINOBJ_vf141 (0x004B9ED0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) -> +0x18A0 manager -> +0x18 mock object (vtable slot 65,
// two stack args). The vtable of `this` has slot 136 (0x220, two stack args, RET 8). Both mocks may change memory the original re-reads afterwards: slot 136 changes this+0x18 / +0x30 / +0x34
// (this+0x18 is read AFTER the call); slot 65 changes this+0x34 / +0x30 / sys->0x18A0 / the global g_pSysInterface itself (so each re-read is proven). Paths: alpha == 0xFF with bit 0 set / clear,
// alpha != 0xFF with bit 0 set / clear, this+0x30 == 0, this+0x34 == 0, 1..4 children.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf141.cpp"

namespace {
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
uint8_t* g_self = nullptr;
uint8_t* g_mgr1 = nullptr;

void __fastcall M136(void* self, void*, uint32_t f, uint32_t m1) {
    lab::rec(136, self, f, m1);
    const uint32_t sel = lab::ret32() % 6;
    switch (sel) {
        case 1: lab::put32(g_self, 0x18, lab::ret32()); break;                       // this+0x18 is re-read after the call
        case 2: { const uint32_t r = lab::ret32(); lab::put32(g_self, 0x30, (r & 1) ? 0u : lab::ret32()); break; }
        case 3: lab::put32(g_self, 0x34, lab::ret32() % 5); break;
        default: break;
    }
}
void __fastcall M65(void* obj, void*, uint32_t a, uint32_t b) {
    lab::rec(65, obj, a, b, lab::get32(g_self, 0x18));
    const uint32_t sel = lab::ret32() % 8;
    switch (sel) {
        case 1: lab::put32(g_self, 0x34, lab::ret32() % 5); break;
        case 2: lab::put32(g_self, 0x30, lab::ret32()); break;
        case 3: lab::putp(g_sysA->blk, 0x18A0, g_mgr1); break;
        case 4: g_sc->globalPtr(0x006A8C64, g_sysB->blk, 0); break;
        case 5: g_sc->globalPtr(0x006A8C64, g_sysA->blk, 0); break;
        case 6: lab::put32(g_self, 0x34, 0); break;
        default: break;
    }
}
} // namespace

LAB_TEST(0x004B9ED0, 146, ZWINOBJ_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = 0 / the last [this+0x34]
    const Fn original = (Fn)0x004B9ED0;
    lab::MockVT vt, vtSelf;
    vt.set(65, (void*)&M65);
    vtSelf.set(136, (void*)&M136);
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
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj0, 0, vt.slot); lab::putp(obj1, 0, vt.slot); lab::putp(obj2, 0, vt.slot);
        lab::putp(mgr0, 0x18, obj0); lab::putp(mgr1, 0x18, obj1); lab::putp(mgr2, 0x18, obj2);
        lab::putp(sysA.blk, 0x18A0, mgr0);
        lab::putp(sysB.blk, 0x18A0, mgr2);
        sc.globalPtr(0x006A8C64, sysA.blk, 0);
        const uint32_t kind = c.rng.below(8);
        if (kind == 0) lab::put32(self, 0x30, 0);
        else lab::put32(self, 0x30, c.rng.u32());
        if (kind == 1) lab::put32(self, 0x34, 0);
        else lab::put32(self, 0x34, 1 + c.rng.below(4));
        const uint32_t pick = c.rng.below(4);
        uint32_t alpha = (pick == 0) ? 0xFFu : (pick == 1) ? (c.rng.u32() & 0xFFu) : c.rng.u32();   // 0xFF, byte values, full dwords (cmp is on all 32 bits)
        if (c.rng.below(10) == 0) alpha = 0xFFFFFF00u | (alpha & 0xFFu);                               // low byte 0xFF-ish but not equal to 0xFF as a dword
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, alpha); }, [&] { return h2::impl::ZWINOBJ_vf141(self, nullptr, alpha); });
    }
    sc.globalPtr(0x006A8C64, sysA.blk, 0);
}
