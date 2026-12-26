// Differential test: ZEngineDataBase_CloseDown (0x00421C30) against the original code. Global fixtures: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x189C and +0x18A0 hold pointers to mock objects or 0)
// and 0x006A8C7C (g_pScriptDll, a mock object or null); each object's vtable slot 6 (`call [..+0x18]`, no stack arguments) is a mock. Direct callees mocked at their call sites: 0x004216D0 and
// 0x00420070 (__thiscall, RET 0) and the tail target 0x00422E20 (RET 0; like the real FreeSceneMemory the mock writes EAX on every path: its first instructions load EAX from [g_pSysInterface]).
// The full EAX is compared, so the result must be the tail call's.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CloseDown.cpp"

LAB_TEST(0x00421C30, 79, ZEngineDataBase_CloseDown) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00421C30;
    lab::CallMocks cm;
    cm.mock(0x004216D0, (void*)&lab::MockU32<0x004216D0>::fn);
    cm.mock(0x00420070, (void*)&lab::MockU32<0x00420070>::fn);
    cm.mock(0x00422E20, (void*)&lab::MockU32<0x00422E20>::fn);
    cm.sites({0x00421C33, 0x00421C3A, 0x00421C7A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtC;
    vtA.set(6, (void*)&lab::MockU32<6>::fn);
    vtB.set(6, (void*)&lab::MockU32<6>::fn);
    vtC.set(6, (void*)&lab::MockU32<6>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x40], objB[0x40], objC[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(objC, sizeof objC);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, objC, sizeof objC);
        sys.fill(c.rng);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        lab::putp(objC, 0, vtC.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(3) ? (const void*)objA : nullptr);
        lab::putp(sys.blk, 0x18A0, c.rng.below(3) ? (const void*)objC : nullptr);
        sc.globalPtr(0x006A8C7C, c.rng.below(3) ? (void*)objB : nullptr, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_CloseDown(self, nullptr); });
    }
}
