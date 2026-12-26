// Differential test: FUN_0046cec0 (0x0046CEC0, __thiscall, one stack argument, RET 4) against the original code: write a zero-extended byte as a dword at the stream cursor [this+8]
// and advance the cursor, after checking cursor+4 <= limit [this+0xC] (unsigned). The limit is driven to equal / one below / one above / random / 0 / 0xFFFFFFFF relative to cursor+4.
// On overflow the global handler g_pInt3Handler (0x006A8C88, declared) is called: a NAKED mock that logs ECX (= the limit) and its entry EAX (= the handler address), returns that EAX
// unchanged / with only AL replaced / random (the original's EAX at the ret IS the handler's result), and sometimes MOVES the cursor field (the original re-reads it after the handler).
// With the global 0 the original reaches INT3 (EAX = 0): a vectored handler logs and steps over the breakpoint for both sides. EAX is compared in full.
// Not driven: a cursor whose +4 wraps past 0xFFFFFFFF (the store would fault); what the real handler does with EDX (the original leaves it unset, the mock ignores it).
#include "lab.h"
#include "../../src/engine/FUN_0046cec0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_buf = nullptr;
uint32_t __cdecl HH(uint32_t ecxIn, uint32_t eaxIn) {
    lab::rec(0x006A8C88u, nullptr, ecxIn, eaxIn);
    if (lab::ret32() % 4 == 0) lab::putp(g_self, 8, g_buf + 4 * (lab::ret32() % 8));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MH() { __asm { push eax
                                      push ecx
                                      call HH
                                      add  esp, 8
                                      ret } }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);                                                                   // the breakpoint is part of the log: both sides must reach it
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0046CEC0, 48, FUN_0046cec0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046CEC0;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x20], buf[0x40];
    g_self = self;
    g_buf = buf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t cur = (uint32_t)(uintptr_t)(buf + 4 * c.rng.below(16));
        lab::put32(self, 8, cur);
        uint32_t limit;
        switch (c.rng.below(8)) {
            case 0: limit = cur + 4; break;
            case 1: limit = cur + 3; break;
            case 2: limit = cur + 5; break;
            case 3: limit = cur + 4; break;
            case 4: limit = c.rng.u32(); break;
            case 5: limit = 0; break;
            case 6: limit = 0xFFFFFFFFu; break;
            default: limit = cur - 1; break;
        }
        lab::put32(self, 0xC, limit);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&MH);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_0046cec0(self, nullptr, v); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
