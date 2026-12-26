// Differential test: FUN_0046d030 (0x0046D030, __thiscall, one stack argument, RET 4) against the original code: read a dword at the stream cursor [this+8] as a bool, store
// (dword != 0) as ONE byte through the argument pointer and advance the cursor, after checking cursor+4 <= limit [this+0xC] (unsigned). The limit is driven to equal / one below / one
// above / random / 0 / 0xFFFFFFFF relative to cursor+4; the stream dword is zero in a third of the cases. On overflow the global handler g_pInt3Handler (0x006A8C88, declared) is called:
// a plain `void __cdecl()` mock that logs its call and sometimes MOVES the cursor field (the original re-reads it after the handler); its result is dead (EAX is reloaded). With the
// global 0 the original reaches INT3: a vectored handler logs and steps over the breakpoint for both sides. In one case of eight the output pointer ALIASES the cursor field (the
// cursor store precedes the byte store). EAX (the new cursor) is compared in full.
// Not driven: a cursor whose +4 wraps past 0xFFFFFFFF (the read would fault); what the real handler does with ECX/EDX (the mock ignores them).
#include "lab.h"
#include "../../src/engine/FUN_0046d030.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_buf = nullptr;
void __cdecl Handler() {
    lab::rec(0x006A8C88u, nullptr);
    if (lab::ret32() % 4 == 0) lab::putp(g_self, 8, g_buf + 4 * (lab::ret32() % 8));
}
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);                                                                   // the breakpoint is part of the log: both sides must reach it
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0046D030, 56, FUN_0046d030) {
    typedef uint32_t(__thiscall * Fn)(void*, uint8_t*);
    const Fn original = (Fn)0x0046D030;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x20], buf[0x40], outb[0x10];
    g_self = self;
    g_buf = buf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(outb, sizeof outb);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, outb, sizeof outb);
        for (int k = 0; k < 16; ++k) {                       // zero / one / only a high bit / only the low byte / only bit 8 / random
            static const uint32_t bv[] = {0u, 1u, 0x80000000u, 0xFFu, 0x100u, 0x01000000u};
            const uint32_t pick = c.rng.below(9);
            if (pick < 6) lab::put32(buf, 4 * k, bv[pick]);
        }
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
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint8_t* const out = (c.rng.below(8) == 0) ? self + 8 + c.rng.below(4) : outb + c.rng.below(16);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_0046d030(self, nullptr, out); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
