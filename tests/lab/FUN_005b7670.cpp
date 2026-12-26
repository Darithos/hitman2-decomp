// Differential test: FUN_005b7670 (0x005B7670, __cdecl(a, b), plain RET) against the original. a and b point at string-pointer slots; the two strings live in
// one arena block with random lengths 0..24 (equal lengths in 1 case of 4, so `jb` sees below / equal / above). strncmp 0x005A9740 (site 0x005B76AA,
// __cdecl 3 arguments) is a CallMocks mock that logs both pointers and the count and returns a random EAX (= the function's EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7670.cpp"

namespace {
uint32_t __cdecl t5b7670_MCmp(const char* s1, const char* s2, uint32_t n) {
    lab::rec(0x005A9740, nullptr, s1, s2, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B7670, 70, FUN_005b7670) {
    typedef uint32_t(__cdecl * Fn)(const char**, const char**);
    const Fn original = (Fn)0x005B7670;
    lab::CallMocks cm;
    cm.mock(0x005A9740, (void*)&t5b7670_MCmp);
    cm.sites({0x005B76AA});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) static uint8_t arena[0x80];
    const char** const pa = (const char**)(arena + 0x00);
    const char** const pb = (const char**)(arena + 0x08);
    char* const sa = (char*)(arena + 0x10);
    char* const sb = (char*)(arena + 0x40);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t la = c.rng.below(25);
        const uint32_t lb = (c.rng.below(4) == 0) ? la : c.rng.below(25);
        for (uint32_t k = 0; k < la; ++k) sa[k] = (char)('A' + c.rng.below(26));
        sa[la] = 0;
        for (uint32_t k = 0; k < lb; ++k) sb[k] = (char)('A' + c.rng.below(26));
        sb[lb] = 0;
        lab::putp(pa, 0, sa);
        lab::putp(pb, 0, sb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pa, pb); }, [&] { return h2::impl::FUN_005b7670(pa, pb); });
    }
}
