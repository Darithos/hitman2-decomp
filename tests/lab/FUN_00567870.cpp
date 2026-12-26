// Differential test: FUN_00567870 (0x00567870, gui_if.cpp): __thiscall, no stack argument, plain RET (ECX unused). Global g_pSysInterface (0x006A8C64) through the sysif fixture (E = [sys+0x98]), read
// twice by the function. Mocks: 0x00422270 (thiscall RET 0 on E, site 0x0056787C, returns the scene sub-object X); X slot 34 (+0x88, pops 2: (0x00686370, &id), fills id with a scripted value);
// 0x00424330 (thiscall RET 4 on E, site 0x005678AD, (id) returns a random full EAX). EAX = the 0x00424330 result in full. The receiver class of slot 34 is the unidentified scene sub-object;
// the pop count (2) is forced by the function's own stack use (the local read right after the call).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00567870.cpp"

namespace {
uint8_t* g_sre567870X = nullptr;
uint32_t __fastcall sre567870_422270(void* self, void*) { lab::rec(0x00422270, self); return (uint32_t)(uintptr_t)g_sre567870X; }
uint32_t __fastcall sre567870_424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); return lab::ret32(); }
uint32_t __fastcall sre567870_34(void* self, void*, uint32_t name, uint32_t* out) { lab::rec(34, self, name, *out); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x00567870, 68, FUN_00567870) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00567870;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&sre567870_422270);
    cm.mock(0x00424330, (void*)&sre567870_424330);
    cm.sites({0x0056787C, 0x005678AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x40];
    g_sre567870X = X;
    lab::MockVT xvt;
    xvt.set(34, (void*)&sre567870_34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        sys.fill(c.rng);
        lab::putp(X, 0, xvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00567870(self, nullptr); });
    }
}
