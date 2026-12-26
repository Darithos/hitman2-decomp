// Differential test: FUN_00409610 (0x00409610, plain RET, __thiscall) against the original. The object holds a 512-entry table of 9-byte entries at +0x10 and the used-count at +0x1210. Cases: count == 0x200
// (the handler in the global 0x006A8C88 is called with ECX = this, or, when the global is 0, the INT3 at 0x0040962C is hit: a vectored handler logs it and resumes right after it, for both sides),
// a free entry at a random index (dword at +0 == 0 and dword at +5 == 0), entries with only one of the two dwords zero in front of it, and no free entry at all (EAX = 0). The handler mock only logs.
// LIMIT: the INT3 path is driven through the vectored handler (not a real debugger).
#include "lab.h"
#include "../../src/engine/FUN_00409610.cpp"

namespace {
volatile bool g_f9610Armed = false;
LONG CALLBACK F9610_BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_f9610Armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip = (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress + 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
}

LAB_TEST(0x00409610, 76, FUN_00409610) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00409610;
    PVOID veh = AddVectoredExceptionHandler(1, F9610_BreakVeh);
    g_f9610Armed = true;
    alignas(16) uint8_t self[0x1220];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 0x200; ++k) {                         // every entry used by default: dword +0 nonzero
            uint8_t* e = self + 0x10 + 9 * k;
            uint32_t v = c.rng.u32() | 1u;
            memcpy(e, &v, 4);
            if (c.rng.below(4) == 0) { memset(e, 0, 4); v = c.rng.u32() | 1u; memcpy(e + 5, &v, 4); }   // dword +0 zero but +5 nonzero: not free
        }
        const int kind = (int)c.rng.below(5);
        if (kind != 0) {                                           // a free entry (kind 0: none)
            const int k = (int)c.rng.below(0x200);
            memset(self + 0x10 + 9 * k, 0, 4);
            memset(self + 0x10 + 9 * k + 5, 0, 4);
        }
        const uint32_t cnt = (c.rng.below(3) == 0) ? 0x200u : (c.rng.u32() & 0x3FFu);
        lab::put32(self, 0x1210, cnt);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&lab::MockU32<0x006A8C88>::fn);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00409610(self, nullptr); });
    }
    g_f9610Armed = false;
    RemoveVectoredExceptionHandler(veh);
}
