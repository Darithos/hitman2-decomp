// Differential test: ZActionArbiter_vf005 (0x00463000) against the original code. Lab v2 + global 0x006A8C88 (Int3 handler pointer, null -> INT3 skipped by a vectored handler).
//   Mocked: 0x444EA0 (AL result, junk upper bits), 0x42BDC0 / 0x42BE00 / 0x42BF00 (stream operators: the mock returns a random "stream" that the next call receives as this),
//   0x42BFF0. Real: 0x5E5F20 (dword copy into the staged stack buffer) and 0x5B3060 (mov eax,[ecx]).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf005.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00463000, 472, ZActionArbiter_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00463000;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    lab::CallMocks cm;
    cm.mock(0x00444EA0, (void*)&lab::MockBool<0x00444EA0, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, void*>::fn);
    cm.sites({0x0046300B, 0x00463025, 0x0046302C, 0x00463065, 0x0046306C, 0x00463073, 0x0046307A, 0x00463081, 0x004630A7, 0x004630CA, 0x004630D1, 0x004630D8, 0x004630DF,
              0x0046310A, 0x00463111, 0x00463118, 0x0046311F, 0x0046313C, 0x00463143, 0x00463172, 0x00463179, 0x00463180, 0x00463187, 0x0046318E, 0x0046319C, 0x004631BC,
              0x004631C3, 0x004631CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t arr[0x200];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(stream, sizeof stream);
    sc.global(0x006A8C88, 4);
    static const int32_t kCnt[] = {-1, 0, 1, 2, 3, 5, 6, 0x80000000, -100};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, stream, sizeof stream);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        lab::putp(self, 0x34, (c.rng.below(4) == 0) ? nullptr : (void*)arr);
        lab::put32(self, 0x3C, (uint32_t)kCnt[c.rng.below(9)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZActionArbiter_vf005(self, nullptr, stream); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
