// Differential test: ZPathfinder3_ctor (0x0059A660) against the original code. Lab v2 + globals: g_pSysInterface (0x006A8C64, pointer fixture SysIf) and the byte 0x006965D8 (written 1).
// Mocked: base ctor 0x00455100, helper ctors 0x00598B60 / 0x00598C60 / 0x00599630, the allocator 0x004DFA10 (__cdecl; returns null or a block pointer), the lookup 0x004206E0 (3 times),
// 0x00422270 (returns a mock object with a vtable), 0x00424310 (1 arg) and the virtual call vf19 on that object.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZPathfinder3_ctor.cpp"

namespace {
void* g_zpf3Obj = nullptr;
void* __cdecl ZPF3_MAlloc(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return lab::retPtr(); }
void* __fastcall ZPF3_M422270(void* self, void*) { lab::rec(0x00422270, self); return g_zpf3Obj; }
}

LAB_TEST(0x0059A660, 486, ZPathfinder3_ctor) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059A660;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&lab::MockU32<0x00455100, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&ZPF3_MAlloc);
    cm.mock(0x00598B60, (void*)&lab::MockU32<0x00598B60, uint32_t, uint32_t>::fn);
    cm.mock(0x00598C60, (void*)&lab::MockU32<0x00598C60, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&ZPF3_M422270);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00599630, (void*)&lab::MockU32<0x00599630, uint32_t>::fn);
    cm.sites({0x0059A68F, 0x0059A6AE, 0x0059A6CC, 0x0059A6E1, 0x0059A6FC, 0x0059A772, 0x0059A799, 0x0059A7C1, 0x0059A7D9, 0x0059A7EE, 0x0059A803, 0x0059A81E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t eo[0x40];
    alignas(16) uint8_t b1[0x20], b2[0x20];
    lab::MockVT eovt;
    eovt.set(19, (void*)&lab::MockU32<19, uint32_t, uint32_t>::fn);
    g_zpf3Obj = eo;
    lab::g_retPtrs = {nullptr, b1, b2};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eo, sizeof eo);
    sys.declare(sc);
    sc.global(0x006965D8, 1);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eo, sizeof eo);
        lab::putp(eo, 0, eovt.slot);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZPathfinder3_ctor(self, nullptr, a1, a2, a3); });
    }
    lab::g_retPtrs.clear();
}
