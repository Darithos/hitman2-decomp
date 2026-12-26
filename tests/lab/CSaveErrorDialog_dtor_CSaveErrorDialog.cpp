// Differential test: CSaveErrorDialog_dtor_CSaveErrorDialog (0x00558920, scalar deleting destructor) against the original code. The destructor body 0x00558B60 (__thiscall, no stack argument, plain RET, reads ECX
// first) is mocked and logs ECX. The global function pointer g_pInt3Handler (0x006A8C88, declared) is set per case to a plain `void __cdecl()` mock that logs its call, or to 0 (the INT3
// path: a vectored handler continues after the breakpoint, for the original and for the reimplementation alike). The flag's bit 0 is driven both ways; EAX = this is compared in full.
// Not driven: what the real handler does with the registers it is entered with (ECX/EDX are whatever 0x00558B60 left): the mock ignores them.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CSaveErrorDialog_dtor_CSaveErrorDialog.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00558920, 39, CSaveErrorDialog_dtor_CSaveErrorDialog) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00558920;
    lab::CallMocks cm;
    cm.mock(0x00558B60, (void*)&lab::MockU32<0x00558B60>::fn);
    cm.sites({0x00558923});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0x00000100u; break;           // bit 8 only: a byte test must not see it
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::CSaveErrorDialog_dtor_CSaveErrorDialog(self, nullptr, flags); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
