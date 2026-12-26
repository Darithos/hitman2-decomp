// Differential test: ZSIGTE_InitData (0x004A24D0, __thiscall, no stack argument, plain RET) against the original code. g_pSysInterface fixture (sysif.h);
// direct callees mocked: RegisterZMsg 0x004206E0 (__thiscall, 4 args, RET 16, result stored as a word), GetSceneCom 0x00422270 (no arg; returns the
// mock scene-com block `com`), GeomPtrToRef 0x00424310 / GeomRefToPtr 0x00424330 (__thiscall, 1 arg), SetControl 0x005BBFA0 (__thiscall, 2 args, RET 8,
// its EAX is the result). com's vtable: slot 23 (3 args, RET 12) logs; slot 34 (2 args, RET 8) logs the name and, half of the time, stores a random
// value (zero a quarter of the time) through the out pointer (the pointer itself differs between the runs and is not logged). [this+0x7C] = 0 half of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSIGTE_InitData.cpp"

namespace {
uint32_t __fastcall ZsiInitT_Vf34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    if (r & 1) *out = (r & 2) ? 0u : lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x004A24D0, 396, ZSIGTE_InitData) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A24D0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004A24EF, 0x004A2515, 0x004A2538, 0x004A2559, 0x004A2574, 0x004A258F, 0x004A25C4, 0x004A25DF, 0x004A2602, 0x004A263A, 0x004A2652});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT vt;
    vt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(34, (void*)&ZsiInitT_Vf34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(com, 0, vt.slot);
        lab::putp(self, 0x6E, geom);
        if (c.rng.u32() & 1) lab::put32(self, 0x7C, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSIGTE_InitData(self, nullptr); });
    }
}
