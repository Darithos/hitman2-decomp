// Differential test: CLevelControl11_dtor_CLevelControl11 (0x004FAC10, scalar deleting destructor) against the original code. The destructor body 0x004FAC40 (__thiscall, no stack argument,
// plain RET, reads ECX first) is mocked and logs ECX. The global function pointer g_pInt3Handler (0x006A8C88, declared) is set per case to a plain `void __cdecl()` mock that logs its
// call, or to 0 (the INT3 path: a vectored handler continues after the breakpoint, for the original and for the reimplementation alike). The flag's bit 0 is driven both ways;
// EAX = this is compared in full, and the number of INT3 breakpoints executed is logged.
// Not driven: what the real handler does with the registers it is entered with (ECX/EDX are whatever 0x004FAC40 left): the mock ignores them.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl11_dtor_CLevelControl11.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
volatile LONG g_breaks = 0;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    InterlockedIncrement(&g_breaks);
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x004FAC10, 39, CLevelControl11_dtor_CLevelControl11) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004FAC10;
    lab::CallMocks cm;
    cm.mock(0x004FAC40, (void*)&lab::MockU32<0x004FAC40>::fn);
    cm.sites({0x004FAC13});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t flags = c.rng.u32();
        // the number of INT3 breakpoints hit is logged after each call (the null-handler path executes one INT3 in both)
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_breaks = 0; void* const r = original(self, flags); lab::rec(0xB4EA4u, nullptr, (uint32_t)g_breaks); return r; },
                  [&] { g_breaks = 0; void* const r = h2::impl::CLevelControl11_dtor_CLevelControl11(self, nullptr, flags); lab::rec(0xB4EA4u, nullptr, (uint32_t)g_breaks); return r; });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
