// Differential test: FUN_00427b80 (0x00427B80, __thiscall(stream), RET 4) against the original code. Stream slots 3 (one argument), 6 (ptr, 4: writes the next record index into *ptr: 0xFFFFFFFF
// 1 time in 4, else 0..5) and 12 (one argument); direct calls 0x00472240 (thiscall, no argument, returns the record array pointer) and 0x005BF550 (thiscall, RET 4, bool in AL: AL = 0 with random
// upper bits 1 time in 3 -> the null-handler path, else AL != 0) are mocked. The null handler pointer 0x006A8C88 is declared and set to a mock (cdecl, no argument) so the INT3 path is driven only in the
// 1-in-6 cases where the pointer is 0 (a vectored handler logs the breakpoint and resumes after it). EAX is always 0xFFFFFFFF. The stack address of the index slot differs between the two runs: the mock logs only the count argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00427b80.cpp"

namespace {
uint32_t __fastcall B80Slot6(void* self, void*, void* ptr, uint32_t n) {
    lab::rec(6, self, n);
    const uint32_t x = lab::ret32();
    *static_cast<uint32_t*>(ptr) = (x % 4 == 0) ? 0xFFFFFFFFu : (x >> 8) % 6u;
    return lab::ret32();
}
uint32_t __fastcall B80Check(void* self, void*, void* stm) {
    lab::rec(0x005BF550, self, stm);
    const uint32_t x = lab::ret32();
    return (x % 3 == 0) ? (x & 0xFFFFFF00u) : (x | 1u);
}
void __cdecl B80Handler() { lab::rec(0x006A8C88, nullptr); }
volatile bool g_b80Armed = false;
LONG CALLBACK B80Veh(EXCEPTION_POINTERS* e) {
    if (!g_b80Armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);                                   // the breakpoint is part of the log: both sides must reach it
    e->ContextRecord->Eip += 1;                                       // the code after the INT3 is live: resume after it
    return EXCEPTION_CONTINUE_EXECUTION;
}
}

LAB_TEST(0x00427B80, 143, FUN_00427b80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00427B80;
    PVOID veh = AddVectoredExceptionHandler(1, B80Veh);
    g_b80Armed = true;
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    vt.set(6, (void*)&B80Slot6);
    vt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stm, sizeof stm);
    sc.global(0x006A8C88, 4);
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&lab::MockU32<0x00472240>::fn);
    cm.mock(0x005BF550, (void*)&B80Check);
    cm.sites({0x00427B95, 0x00427BD2});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stm, sizeof stm);
        lab::putp(stm, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(6) == 0 ? 0u : (uint32_t)(uintptr_t)&B80Handler);   // 0: the INT3 path (a vectored handler logs it and resumes after it)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stm); }, [&] { return h2::impl::FUN_00427b80(self, nullptr, stm); });
    }
    g_b80Armed = false;
    RemoveVectoredExceptionHandler(veh);
}
