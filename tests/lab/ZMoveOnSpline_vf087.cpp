// Differential test: ZMoveOnSpline_vf087 (0x00592930) against the original code. Lab v2 + global 0x006A8C88 (g_pInt3Handler, a function pointer: null, or a mock function that logs).
//   Direct call 0x0043E7D0 is mocked (__thiscall-style, 2 stack args, full EAX result; it logs ECX = this and both arguments). The message is 0x401 in the LOW 16 bits half of the time
//   (the upper 16 bits are random: `cmp di,0x401` must ignore them), also 0x400/0x402/0x4401 style neighbours. The INT3 path (handler null) is taken in both the original and the
//   reimplementation: a vectored exception handler (installed here) skips the breakpoint. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf087.cpp"

namespace {
int g_bp = 0;                                                    // breakpoints skipped (for the log of the test)
LONG CALLBACK SkipBreak(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (*reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip) == 0xCC) e->ContextRecord->Eip += 1;    // resume after the INT3 (x86 reports Eip AT the int3)
    ++g_bp;
    lab::rec(0xCCCCCCCCu, nullptr);                                 // the breakpoint shows up in the call log of both runs
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl Hook() { lab::rec(0x006A8C88u, nullptr); }         // the global hook: a plain no-argument function
}

LAB_TEST(0x00592930, 63, ZMoveOnSpline_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00592930;
    lab::CallMocks cm;
    cm.mock(0x0043E7D0, (void*)&lab::MockU32<0x0043E7D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00592952, 0x00592965});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, SkipBreak);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    static const uint16_t lows[] = {0x401, 0x401, 0x400, 0x402, 0x0001, 0x4010, 0x0401 & 0xFF};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.u32() & 3) ? (uint32_t)(uintptr_t)&Hook : 0u);      // null hook = the INT3 path
        const uint16_t low = (c.rng.u32() & 1) ? (uint16_t)0x401 : (c.rng.u32() & 1 ? lows[c.rng.below(sizeof lows / sizeof lows[0])] : (uint16_t)c.rng.u32());
        const uint32_t msg = (c.rng.u32() & 0xFFFF0000u) | low;
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, arg); }, [&] { return h2::impl::ZMoveOnSpline_vf087(self, nullptr, msg, arg); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_bp == 0) c.fail("the INT3 path was never taken");
}
