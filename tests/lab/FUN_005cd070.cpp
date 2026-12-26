// Differential test: FUN_005cd070 (0x005CD070) against the original code. __stdcall-like (RET 4, one stack argument = a C string pointer, never dereferenced here), global table of 75 five-byte records
// (0x0069A268: byte value, 0x0069A269: name pointer; declared as one 376-byte global fixture, randomised per case). 0x00619070 (the case-insensitive compare) is mocked as a __cdecl function with two
// stack arguments (caller pops 8): it returns 0 exactly at the scripted call number (a hit at record 0..74, or never) and a random non-zero value otherwise. EAX compared in full: the table byte on a hit,
// the last non-zero result with AL cleared on a miss.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cd070.cpp"

namespace {
uint32_t t05cd070_cnt = 0, t05cd070_target = 0;
uint32_t __cdecl t05cd070_Cmp(const char* a, const char* b) {         // 0x00619070
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    ++t05cd070_cnt;
    const uint32_t r = lab::ret32() | 1u;
    return t05cd070_cnt == t05cd070_target ? 0u : r;
}
}

LAB_TEST(0x005CD070, 69, FUN_005cd070) {
    typedef uint32_t(__stdcall * Fn)(const char*);
    const Fn original = (Fn)0x005CD070;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&t05cd070_Cmp);
    cm.sites({0x005CD088});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.global(0x0069A268, 376);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const char* name = (const char*)(uintptr_t)(c.rng.u32() | 0x10000u);
        switch (c.rng.below(5)) {
            case 0: t05cd070_target = 1; break;                 // first record
            case 1: t05cd070_target = 75; break;                // last record
            case 2: t05cd070_target = 76 + c.rng.below(3); break;   // never: falls out of the loop
            default: t05cd070_target = 1 + c.rng.below(75); break;
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { t05cd070_cnt = 0; return original(name); },
                  [&] { t05cd070_cnt = 0; return h2::impl::FUN_005cd070(nullptr, nullptr, name); });
    }
}
