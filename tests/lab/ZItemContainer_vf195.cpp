// Differential test: ZItemContainer_vf195 (0x00479770) against the original code. Lab v2 + global fixture.
//   * 0x004797A0 (destructor body, __thiscall, plain RET, call site 0x00479773) is mocked: logs ECX, random result (ignored by the function);
//   * the global function pointer g_pInt3Handler (0x006A8C88) is declared and set per case to a handler mock (logs that it was called, writes a random EAX: the function ignores it) or to 0 (the INT3 path:
//     a vectored handler continues after the breakpoint, for the original and for the reimplementation alike);
//   * bit 0 of the argument decides whether the handler path is taken at all; the other flag bits are random. EAX (= this on every path) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf195.cpp"

namespace {
void __cdecl Handler() {
    lab::rec(0x006A8C88u, nullptr);
}
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::g_env.log.push_back(0xB3B3B3B3u);                                      // the breakpoint is part of the compared call log: the reimplementation must execute it too
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00479770, 39, ZItemContainer_vf195) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00479770;
    lab::CallMocks cm;
    cm.mock(0x004797A0, (void*)&lab::MockU32<0x004797A0>::fn);
    cm.sites({0x00479773});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t flags = (i % 5 == 0) ? 0xFFFFFFFEu : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZItemContainer_vf195(self, nullptr, flags); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
