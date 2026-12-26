// Differential test: FUN_0041a5e0 (0x0041A5E0) against the original code (RET 8, two string pointers, ECX not read). The global g_pSysInterface (0x006A8C64) is only passed as ECX
// to 0x0041A060 (a2 path) / 0x00419FE0 (a1 path), both __thiscall with RET 4 and mocked at their call sites; the global is declared with random content (never dereferenced).
// Paths: a2 non-empty; a2 null/empty then a1 non-empty; both null/empty (EAX = a1: null or pointer to an empty string).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a5e0.cpp"

LAB_TEST(0x0041A5E0, 56, FUN_0041a5e0) {
    typedef uint32_t(__stdcall * Fn)(const void*, const void*);
    const Fn original = (Fn)0x0041A5E0;
    lab::CallMocks cm;
    cm.mock(0x0041A060, (void*)&lab::MockU32<0x0041A060, uint32_t>::fn);
    cm.mock(0x00419FE0, (void*)&lab::MockU32<0x00419FE0, uint32_t>::fn);
    cm.sites({0x0041A5F4, 0x0041A610});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t s1[8], s2[8];
    lab::Scene sc;
    sc.add(s1, sizeof s1);
    sc.add(s2, sizeof s2);
    sc.global(0x006A8C64, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, s1, sizeof s1);
        lab::fill(c.rng, s2, sizeof s2);
        sc.randomizeGlobals(c.rng);
        const uint32_t m = c.rng.below(9);
        if (m & 1) s1[0] = 0;                         // a1 string empty
        if (m & 2) s2[0] = 0;                         // a2 string empty
        if (s1[0] == 0 && c.rng.coin()) s1[1] = (uint8_t)c.rng.u32();
        const uint8_t* a1 = (m & 4) ? nullptr : s1;   // a1 null
        const uint8_t* a2 = (m == 8) ? nullptr : s2;  // a2 null
        if (c.rng.below(5) == 0) a2 = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, a2); },
                  [&] { return h2::impl::FUN_0041a5e0(nullptr, nullptr, (const char*)a1, (const char*)a2); });
    }
}
