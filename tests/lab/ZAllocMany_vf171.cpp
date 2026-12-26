// Differential test: ZAllocMany_vf171 (0x00460990) against the original code. Lab v2 + global fixture 0x006A8C88 (the assert-handler function pointer).
//   * the direct call 0x004609C0 (site 0x00460993; __thiscall, RET 0) is mocked;
//   * the global function pointer 0x006A8C88 is set per case to a mock handler (`call eax`, logged) or to 0 (the original executes INT3 and falls through; so does the
//     reimplementation's __debugbreak(): a vectored exception handler registered by this test resumes after the breakpoint, for both sides);
//   * flags: bit 0 set / clear, with the other bits random (only bit 0 of the low byte matters).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf171.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
long g_breaks = 0;
LONG CALLBACK SkipInt3(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* at = (const uint8_t*)e->ExceptionRecord->ExceptionAddress;
    if (*at != 0xCC) return EXCEPTION_CONTINUE_SEARCH;
    ++g_breaks;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)at) e->ContextRecord->Eip += 1;          // resume after the INT3
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00460990, 39, ZAllocMany_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00460990;
    lab::CallMocks cm;
    cm.mock(0x004609C0, (void*)&lab::MockU32<0x004609C0>::fn);
    cm.sites({0x00460993});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    void* veh = AddVectoredExceptionHandler(1, &SkipInt3);
    g_breaks = 0;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (i % 3 == 2) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint32_t flags = c.rng.u32();
        switch (i % 4) {
            case 0: flags |= 1u; break;
            case 1: flags &= ~1u; break;
            case 2: flags = (flags & 0xFFFFFF00u) | 1u; break;          // bit 0 of the low byte set
            default: flags = (flags & 0xFFFFFF00u) | 0xFEu; break;      // low byte even with the upper bits random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZAllocMany_vf171(self, nullptr, flags); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_breaks == 0) c.fail("the INT3 path was never taken");
}
