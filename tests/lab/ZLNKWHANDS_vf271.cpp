// Differential test: ZLNKWHANDS_vf271 (0x00480990): jump table (15 entries), default path with the handler global [0x006A8C88] (called, or INT3 when it is 0), RET 8.
//   * g_pSysInterface = SysIf fixture (engine at sys+0x98); 0x00424330 (site 0x004809A6, __thiscall RET 4) and 0x00484BA0 (site 0x004809D0, RET 4) mocked and logged;
//   * `this` has a mock vtable: slot 241 (RET 4: returns a scripted value passed on as an object), slot 240 (RET 4: its result is the function's EAX, full 32 bits compared);
//   * the argument `kind` covers 0 (default), 1..15 (every table entry), 16.. and 0xFFFFFFFF/random (default); `ref` is random;
//   * [0x006A8C88] is a declared global: a handler (logged) or 0 (INT3). The INT3 is answered by a vectored handler that steps over it, in BOTH runs (the original and ours execute `int3`
//     and then simply continue), so the path is compared like any other.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf271.cpp"

namespace {
volatile bool g_vehOn = false;
void Handler() { lab::rec(0x006A8C88u, nullptr); }
LONG CALLBACK IntVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCC00CC00u, nullptr);                                                  // the breakpoint is part of the log: the original and ours must both hit it
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00480990, 151, ZLNKWHANDS_vf271) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00480990;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00484BA0, (void*)&lab::MockU32<0x00484BA0, uint32_t>::fn);
    cm.sites({0x004809A6, 0x004809D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(241, (void*)&lab::MockU32<241, uint32_t>::fn);
    vt.set(240, (void*)&lab::MockU32<240, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    PVOID veh = AddVectoredExceptionHandler(1, IntVeh);
    g_vehOn = true;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vt.slot);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint32_t kind;
        switch (i % 4) {
            case 0: kind = (uint32_t)(i / 4) % 18u; break;                       // 0..17: every table entry, 0 and 16, 17
            case 1: kind = 1u + c.rng.below(15); break;
            case 2: kind = 0xFFFFFFF0u + c.rng.below(16); break;                 // wraps: kind-1 huge, and 0xFFFFFFFF
            default: kind = c.rng.u32(); break;
        }
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, kind, ref); }, [&] { return h2::impl::ZLNKWHANDS_vf271(self, nullptr, kind, ref); });
    }
    g_vehOn = false;
    RemoveVectoredExceptionHandler(veh);
}
