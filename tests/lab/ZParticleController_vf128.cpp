// Differential test: ZParticleController_vf128 (0x00446B40) against the original code. The mock object holds the 128-entry table (8 bytes per entry) at +0x2801C; the test drives
// every outcome: the pointer found at a random index, a free slot at a random index (incl. ptr == 0), the table completely full with no match (the global 0x006A8C88 holds a handler,
// or null = INT3). The handler mock is a naked function that logs and sometimes returns its ENTRY EAX unchanged (the original calls it with EAX = the handler pointer, so
// the reimplementation only matches when it preloads EAX the same way). The INT3 raises EXCEPTION_BREAKPOINT: a vectored handler of this test logs it and resumes after the INT3.
// Only the table (0x400 bytes at +0x2801C) is a Scene region; the rest of the 0x28420-byte object is not touched by this function.
#include "lab.h"
#include "../../src/engine/ZParticleController_vf128.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // resume after the INT3 whichever way Eip was reported
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn) {
    lab::rec(0x00006A88u, nullptr);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {                          // called with `call eax`: EAX = its own address; cdecl, no arguments
    __asm {
        push eax
        call HHandler
        add  esp, 4
        ret
    }
}
alignas(16) uint8_t g_table[0x400];
} // namespace

LAB_TEST(0x00446B40, 63, ZParticleController_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00446B40;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    // the object pointer handed to the function is table - 0x2801C: the function only ever touches [this + 0x2801C ... + 0x41C)
    uint8_t* const self = g_table - 0x2801C;
    lab::Scene sc;
    sc.add(g_table, sizeof g_table);
    sc.global(0x006A8C88);                                          // g_pInt3Handler
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_table, sizeof g_table);
        for (int k = 0; k < 0x80; ++k) if (lab::get32(g_table, k * 8) == 0) lab::put32(g_table, k * 8, 0x1000u + (uint32_t)k);   // random fill: make every entry non-zero
        uint32_t ptr = c.rng.u32() | 0x80000000u;                   // random pointer value, never equal to the 0x1000+k filler
        const unsigned kind = c.rng.below(8);
        const unsigned k = c.rng.below(0x80);
        if (kind < 3) {                                             // found at index k (entries before it differ from ptr and are non-zero)
            lab::put32(g_table, k * 8, ptr);
            if (c.rng.coin()) lab::put32(g_table, ((k + 1) & 0x7F) * 8, ptr);   // a duplicate later (or wrapped to an earlier index): the FIRST match counts
        } else if (kind < 5) {                                      // first free slot at k; later slots may be free or hold ptr
            lab::put32(g_table, k * 8, 0);
            if (c.rng.coin() && k + 1 < 0x80) lab::put32(g_table, (k + 1) * 8, c.rng.coin() ? 0u : ptr);
            if (kind == 4 && c.rng.coin()) ptr = 0;                 // ptr == 0 is stored into the free slot
        } else if (kind == 5) {                                     // free slot at index 0 / last index
            lab::put32(g_table, (c.rng.coin() ? 0 : 0x7F) * 8, 0);
        }                                                           // kind 6, 7: full table, no match: the handler path
        if (kind == 3) lab::put32(g_table, 0, ptr);                 // found at index 0
        sc.randomizeGlobals(c.rng);
        const unsigned h = c.rng.below(3);
        sc.setG<uint32_t>(0x006A8C88, h == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);   // null handler: INT3
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ptr, a2); }, [&] { return h2::impl::ZParticleController_vf128(self, nullptr, ptr, a2); });
    }
    RemoveVectoredExceptionHandler(veh);
}
