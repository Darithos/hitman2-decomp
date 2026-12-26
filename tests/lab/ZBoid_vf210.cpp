// Differential test: ZBoid_vf210 (0x004F7BA0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x189C holds the manager object `mgr` (null in 1/4 of the
// cases: the original tests it) with a mock vtable (slot 24, 2 stack args, zero about half of the time). `this` has a mock vtable with slot 9 (no stack args). Direct calls mocked:
// 0x00441320 (__thiscall, 6 stack args, zero about half of the time) and 0x004242C0 (__stdcall, 1 stack arg, returns an engine object or null; the object's +0x58/+0x5C are updated).
// EAX is compared in full (0 on the early exits, the 0x00441320 result otherwise).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf210.cpp"

namespace {
uint32_t __stdcall Mock4242C0(uint32_t a) {
    lab::rec(0x004242C0, nullptr, a);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
}

LAB_TEST(0x004F7BA0, 127, ZBoid_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F7BA0;
    lab::CallMocks cm;
    cm.mock(0x00441320, (void*)&lab::MockZ<0x00441320, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004242C0, (void*)&Mock4242C0);
    cm.sites({0x004F7BDF, 0x004F7BF7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t mgr[0x20];
    alignas(16) uint8_t eobj[0x80];
    lab::MockVT selfVt, mgrVt;
    selfVt.set(9, (void*)&lab::MockU32<9>::fn);
    mgrVt.set(24, (void*)&lab::MockZ<24, uint32_t, uint32_t>::fn);
    lab::g_retPtrs.assign({(void*)eobj, (void*)nullptr});
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sc.add(eobj, sizeof eobj);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, eobj, sizeof eobj);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(mgr, 0, mgrVt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) == 0 ? (void*)nullptr : (void*)mgr);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZBoid_vf210(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
