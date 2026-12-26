// Differential test: FUN_005ba5d0 (0x005BA5D0, __thiscall, no stack argument): zero 0x70 bytes at this, call manager.vf13(this) (slot 13 of the object at [[g_pSysInterface+0x98]+4], one argument,
// scripted mock) and 0x005C2BE0(this) (__thiscall, plain RET, mocked at 0x005BA5F7), then fix up fields +0x3C / +0x54 / +0x58 / +0x6C. EAX = this, compared in full. The mocks write
// into this+0x3C (a random dword) so the original's RE-READ of [this+0x3C] after the calls is checked. Global fixture g_pSysInterface (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005ba5d0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M13(void* self, void*, void* a) {
    lab::rec(13, self, a);
    if (lab::ret32() & 1) lab::put32(g_self, 0x3C, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M2BE0(void* self, void*) {
    lab::rec(0x005C2BE0, self);
    if (lab::ret32() & 1) lab::put32(g_self, 0x3C, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x005BA5D0, 72, FUN_005ba5d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BA5D0;
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&M2BE0);
    cm.sites({0x005BA5F7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT mvt;
    mvt.set(13, (void*)&M13);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t mgr[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.engine, 4, mgr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ba5d0(self, nullptr); });
    }
}
