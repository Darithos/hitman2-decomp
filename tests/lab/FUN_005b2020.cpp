// Differential test: FUN_005B2020 (0x005B2020) against the original code. TRUE register convention (ECX = name, EDX = pattern, plain RET, no stack args); EAX compared in full (0 / -1 / 1 / the compare callee's random EAX).
// The original is called through a small naked thunk that loads ECX and EDX. Mocks at all six call sites: 0x005A0ED0 (strchr: REAL semantics on the test strings, cdecl (s, c), logs the arguments), 0x00619100 (strncmpi, cdecl (a, b, n): zero a
// third of the time), 0x00619070 (strcmpi, cdecl (a, b): random full EAX). Names and patterns are short strings over {a, b, *} so that the leading / middle / trailing wildcard, "**", empty and no-wildcard paths are all driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b2020.cpp"

namespace {
char Tw_name[0x40], Tw_pat[0x40];
uint32_t __cdecl Tw_M5a0ed0(const char* s, int c) {
    lab::rec(0x005A0ED0u, nullptr, (uint32_t)(uintptr_t)s, (uint32_t)c);
    for (; *s; ++s) if (*s == (char)c) return (uint32_t)(uintptr_t)s;
    return 0;
}
uint32_t __cdecl Tw_M619100(const char* a, const char* b, uint32_t n) {
    lab::rec(0x00619100u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, n);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
uint32_t __cdecl Tw_M619070(const char* a, const char* b) {
    lab::rec(0x00619070u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    return lab::ret32();
}
__declspec(naked) uint32_t Tw_call(const char* /*name*/, const char* /*pat*/) {      // __cdecl(name, pat): ECX = name, EDX = pat, call the original
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, 0x005B2020
        jmp  eax
    }
}
} // namespace

LAB_TEST(0x005B2020, 291, FUN_005b2020) {
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&Tw_M5a0ed0);
    cm.mock(0x00619100, (void*)&Tw_M619100);
    cm.mock(0x00619070, (void*)&Tw_M619070);
    cm.sites({0x005B203E, 0x005B2076, 0x005B209E, 0x005B20B7, 0x005B2121, 0x005B2133});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Tw_name, sizeof Tw_name);
    sc.add(Tw_pat, sizeof Tw_pat);
    for (int i = 0; i < 12000; ++i) {
        memset(Tw_name, 0, sizeof Tw_name);
        memset(Tw_pat, 0, sizeof Tw_pat);
        const uint32_t ln = c.rng.below(10), lp = c.rng.below(9);
        for (uint32_t k = 0; k < ln; ++k) Tw_name[k] = (char)('a' + c.rng.below(2));
        for (uint32_t k = 0; k < lp; ++k) Tw_pat[k] = c.rng.below(3) == 0 ? '*' : (char)('a' + c.rng.below(2));
        const uint32_t pin = c.rng.below(8) == 0 ? 1 : 0;
        if (pin) { Tw_pat[0] = '*'; Tw_pat[1] = '*'; }
        typedef uint32_t(__cdecl * Fn)(const char*, const char*);
        const Fn original = (Fn)&Tw_call;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tw_name, Tw_pat); }, [&] { return h2::impl::FUN_005b2020(Tw_name, Tw_pat); });
    }
}
