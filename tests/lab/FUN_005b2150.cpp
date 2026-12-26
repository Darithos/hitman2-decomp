// Differential test: FUN_005b2150 (0x005B2150, true register convention ECX = s1, EDX = s2). Two strings of random length (0..40) built from a tiny alphabet; the cases cover n1 < n2
// (returns 1), n1 == n2, n1 > n2, an empty s2 and an s2 that equals the tail of s1. The __strcmpi callee (0x00619070, __cdecl, 2 args) is mocked and logs both pointers.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b2150.cpp"

namespace {
uint32_t __cdecl MStrcmpi(const char* a, const char* b) { lab::rec(0x00619070u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b); return lab::ret32(); }
}

LAB_TEST(0x005B2150, 84, FUN_005b2150) {
    typedef uint32_t(__fastcall * Fn)(const char*, const char*);
    const Fn original = (Fn)0x005B2150;
    alignas(16) uint8_t b1[64];
    alignas(16) uint8_t b2[64];
    lab::Scene sc;
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&MStrcmpi);
    cm.sites({0x005B2198});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b2, sizeof b2);
        uint32_t n1 = c.rng.below(41), n2 = c.rng.below(41);
        switch (i % 5) {
            case 0: n2 = n1; break;
            case 1: n2 = 0; break;
            case 2: n2 = n1 + 1; break;
            default: break;
        }
        for (uint32_t k = 0; k < n1; ++k) b1[k] = (uint8_t)('a' + c.rng.below(3));
        b1[n1] = 0;
        for (uint32_t k = 0; k < n2; ++k) b2[k] = (uint8_t)('a' + c.rng.below(3));
        b2[n2] = 0;
        if (i % 7 == 0 && n1 >= n2) for (uint32_t k = 0; k < n2; ++k) b2[k] = b1[n1 - n2 + k];
        const char* s1 = (const char*)b1;
        const char* s2 = (const char*)b2;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s1, s2); }, [&] { return h2::impl::FUN_005b2150(s1, s2); });
    }
}
