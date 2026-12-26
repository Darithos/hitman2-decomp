// Differential test: FUN_0053eb30 (0x0053EB30, append (a1, a2) to a table of 8-byte entries at this+0x1C, count at this+0x18, ret 8) against the original code. The global
// function pointer g_pInt3Handler (0x006A8C88, declared) is a plain `void __cdecl()` mock (logs its call) or 0 (the INT3 path, stepped over by a vectored handler for both sides).
// The count is driven to the boundaries of `count + 1 > 0x100` (0xFE, 0xFF: no handler; 0x100, 0x101, 0x1FF: handler, then the store goes past the nominal table end inside the test
// block), to 0xFFFFFFFF (count + 1 wraps to 0: no handler, the stores land on this+0x14 and this+0x18 and the re-read count then comes from a2) and to random small values.
// The full EAX (the new count) and the whole block are compared.
#include "lab.h"
#include "../../src/engine/FUN_0053eb30.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0053EB30, 62, FUN_0053eb30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0053EB30;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    static const uint32_t counts[] = {0u, 1u, 0xFEu, 0xFFu, 0x100u, 0x101u, 0x1FFu, 0xFFFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t cnt = (c.rng.below(3) == 0) ? c.rng.below(0x200) : counts[c.rng.below(sizeof counts / sizeof counts[0])];
        lab::put32(self, 0x18, cnt);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0053eb30(self, nullptr, a1, a2); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
