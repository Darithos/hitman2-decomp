// Differential test: CCutSequence_LoadInit (0x0048FE80, __thiscall, one stack argument = the DBREAD, RET 4) against the original code. Direct callees, all mocked:
// 0x004206E0 RegisterZMsg (RET 0x10, thiscall on [g_pSysInterface+0x98], 4 stack args; only AX is stored, so the mock returns a random 32-bit value: a stored word of junk above bit 15 fails),
// 0x005C1240 twice (DBREAD float cast, float in ST0: normal and special quiet floats, stored with FSTP), 0x005C1330 (DBREAD int cast, all of EAX; zero about half of the time).
// EAX is compared in full: the 0x005C1330 result with only AL replaced by (r != 0). g_pSysInterface is the lab::SysIf fixture (the engine object at +0x98).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequence_LoadInit.cpp"

namespace {
float __fastcall syb_48fe80_F(void* self, void*) {
    lab::rec(0x005C1240, self);
    const uint32_t r = lab::ret32();
    float f;
    if ((r & 3u) == 0u) { const uint32_t u = lab::specialF32q(lab::g_env.ret); std::memcpy(&f, &u, 4); }
    else f = lab::retF();
    return f;
}
} // namespace

LAB_TEST(0x0048FE80, 152, CCutSequence_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048FE80;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1240, (void*)&syb_48fe80_F);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.sites({0x0048FE9D, 0x0048FEC0, 0x0048FEE3, 0x0048FEF2, 0x0048FEFC, 0x0048FF06});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t dbr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dbr, sizeof dbr);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dbr, sizeof dbr);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dbr); }, [&] { return h2::impl::CCutSequence_LoadInit(self, nullptr, dbr); });
    }
}
