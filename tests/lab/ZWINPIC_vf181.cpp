// Differential test: ZWINPIC_vf181 (0x004C4BD0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is `sys.engine`, the ECX of the nine calls).
// The nine calls of 0x004206E0 (__thiscall, 4 stack args, RET 16) are Lab v2 call mocks that log (ECX, name address, 0, 0x0068B030 address, id) and return a random FULL EAX: the function stores
// only the low word of each result in `this` (the neighbouring bytes keep their random fill: width check) and returns the ninth result in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINPIC_vf181.cpp"

namespace {
typedef uint32_t U;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
// The lookup mock may re-point g_pSysInterface at a SECOND sysinterface (half of the time): the function re-reads it before every call (reset to the first one every case).
uint32_t __fastcall M4206E0(void* eng, void*, void* name, U zero, void* sep, U id) {
    lab::rec(0x004206E0, eng, name, zero, sep, id);
    if (lab::ret32() & 1) g_sc->globalPtr(0x006A8C64, g_sys2->blk, 0);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C4BD0, 323, ZWINPIC_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C4BD0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x004C4BEC, 0x004C4C0F, 0x004C4C32, 0x004C4C54, 0x004C4C77, 0x004C4C9A, 0x004C4CBC, 0x004C4CDF, 0x004C4D05});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = &sys2;
    sc.add(self, sizeof self);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                        // reset: a mock of the previous case may have re-pointed it
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINPIC_vf181(self, nullptr); });
    }
}
