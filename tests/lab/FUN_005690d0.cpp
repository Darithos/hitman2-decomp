// Differential test: FUN_005690d0 (0x005690D0, 58 bytes incl. the INT3): state byte [this+4] 0 / 2 -> store; any other value -> call the global handler 0x006A8C88 first (a plain `void __cdecl()` mock that logs the call,
// or null: the INT3 is stepped over for both sides), then the same store. EAX = this is compared in full, the object post-state shows [this+0] = value and [this+4] = 2.
// Not driven: what the real handler does with the registers it is entered with (ECX = this in the original): the mock ignores them.
#include "lab.h"
#include "../../src/engine/FUN_005690d0.cpp"

namespace {
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x005690D0, 58, FUN_005690d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005690D0;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        switch (i % 5) { case 0: self[4] = 0; break; case 1: self[4] = 2; break; case 2: self[4] = 1; break; case 3: self[4] = 4; break; default: self[4] = (uint8_t)c.rng.below(256); break; }
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005690d0(self, nullptr, v); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
