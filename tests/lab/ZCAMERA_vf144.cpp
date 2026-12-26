// Differential test: ZCAMERA_vf144 (0x00430000) against the original code.
//   Global fixture: 0x006A8C88 (g_pInt3Handler, a CODE pointer, declared as an ordinary 4-byte global). The test sets it to a mock handler (logs ECX and returns) or to 0:
//   with 0 the original executes INT3, which a vectored exception handler (installed by this test) skips; it counts each breakpoint into the call log, so original and
//   reimplementation must both hit it. The count at this+0x28 is driven over the JBE boundary (0,1,2,3,...) and over the wrap-around addresses (0xFFFFFFFA stores at
//   this+0x28 itself, 0x3FFFFFFA likewise, 0xFFFFFFFF stores at this+0x1C). The handler mock sometimes changes the count, which the original re-reads.
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf144.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t g_hmode = 0;
void __fastcall Handler(void* self, void*) {
    lab::rec(0x144u, self);
    if (g_hmode & 1) lab::put32(g_self, 0x28, lab::get32(g_self, 0x28) + (g_hmode >> 1 & 3));          // the handler changes the count: it is read AFTER the call
}
LONG CALLBACK SkipInt3(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3u, nullptr);                                                // the breakpoint is part of the log
    e->ContextRecord->Eip += 1;                                                // Windows reports the INT3 itself: step over it
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00430000, 41, ZCAMERA_vf144) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00430000;
    alignas(16) uint8_t self[0x100];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    void* const veh = AddVectoredExceptionHandler(1, SkipInt3);
    static const uint32_t counts[] = {0, 1, 2, 3, 4, 5, 9, 0xFFFFFFFAu, 0x3FFFFFFAu, 0xFFFFFFFFu, 0x40000003u, 0xFFFFFFF9u, 0xFFFFFFFCu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t cnt = (i % 5 == 4) ? c.rng.below(12) : counts[c.rng.below(sizeof counts / sizeof counts[0])];
        lab::put32(self, 0x28, cnt);
        g_hmode = c.rng.u32();
        sc.setG<uint32_t>(0x006A8C88, (c.rng.u32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCAMERA_vf144(self, nullptr, a1); });
    }
    RemoveVectoredExceptionHandler(veh);
}
