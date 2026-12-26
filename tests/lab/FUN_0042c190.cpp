// Differential test: FUN_0042c190 (0x0042C190) against the original code (no arguments, plain RET): two calls of 0x005B3060 (`mov eax,[ecx] ; ret`, __thiscall, no stack argument) on
// g_pSysInterface+0x1A0 and, when the byte the first result points at is 0, on [g_pSysInterface]+0x220 (the global is re-read; the second is a tail jump in the original).
// The callee is mocked at BOTH sites (0x0042C19B call, 0x0042C1B1 jmp) by ONE mock: ECX = sys+0x1A0 -> returns a pointer to one of two test bytes (first byte 0 or non-zero),
// optionally swapping the global to a second system block as a side effect (so the re-read matters); ECX = anything else -> a random full EAX. Full EAX compared.
// Global: 0x006A8C64 (pointer fixture).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042c190.cpp"

namespace {
alignas(16) uint8_t g_sysA[0x300], g_sysB[0x300];
alignas(16) uint8_t g_str0[8], g_str1[8];
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, self);
    if (self == g_sysA + 0x1A0) {                       // the first call: a pointer the original dereferences
        const uint32_t k = lab::ret32();
        void* const r = (k & 2) ? g_str1 : g_str0;
        if (k & 4) { const uint32_t b = (uint32_t)(uintptr_t)g_sysB; memcpy((void*)0x006A8C64, &b, 4); }   // the real callee does not do this: it stresses the re-read of the global
        return (uint32_t)(uintptr_t)r;
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042C190, 39, FUN_0042c190) {
    typedef uint32_t(__stdcall * Fn)();
    const Fn original = (Fn)0x0042C190;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.sites({0x0042C19B, 0x0042C1B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_sysB, sizeof g_sysB);
    sc.add(g_str0, sizeof g_str0);
    sc.add(g_str1, sizeof g_str1);
    sc.globalPtr(0x006A8C64, g_sysA, sizeof g_sysA);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_sysA, sizeof g_sysA);
        lab::fill(c.rng, g_sysB, sizeof g_sysB);
        lab::fill(c.rng, g_str0, sizeof g_str0);
        lab::fill(c.rng, g_str1, sizeof g_str1);
        if (c.rng.below(2)) g_str0[0] = 0;
        if (c.rng.below(2)) g_str1[0] = 0;
        sc.globalPtr(0x006A8C64, g_sysA, 0);            // (re)store the pointer: the mock may have swapped it in the previous case
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0042c190(); });
    }
}
