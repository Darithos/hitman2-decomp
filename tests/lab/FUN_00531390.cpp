// Differential test: FUN_00531390 (0x00531390) against the original code. TRUE REGISTER CONVENTION (ECX = string, EDX = out dword array), no stack argument, plain RET; EAX = the number of
// fields whose value is not -1. Calls _strchr 0x005A0ED0 (__cdecl(s, 0x2C), mocked at 0x005313A8: returns 0 about a third of the time, which drives the inlined `repne scasb` strlen path
// on the REAL string, otherwise s + 0..5) and 0x005312B0 (register convention ECX = start, EDX = length, plain RET; mocked at 0x005313CA, returns -1 about a third of the time).
// The string block always ends with a NUL; some strings are empty or short so the `*s == 0` exit is driven at every loop count.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00531390.cpp"

namespace {
uint32_t __cdecl k1390_Strchr(uint32_t s, uint32_t ch) {
    lab::rec(0x005A0ED0, nullptr, s, ch);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : s + (r >> 8) % 6u;
}
uint32_t __fastcall k1390_Field(void* s, uint32_t len) {
    lab::rec(0x005312B0, s, len);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : r;
}
}

LAB_TEST(0x00531390, 94, FUN_00531390) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00531390;
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&k1390_Strchr);
    cm.mock(0x005312B0, (void*)&k1390_Field);
    cm.sites({0x005313A8, 0x005313CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t str[80];
    alignas(16) uint8_t outv[16];
    lab::Scene sc;
    sc.add(str, sizeof str);
    sc.add(outv, sizeof outv);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, str, sizeof str);
        lab::fill(c.rng, outv, sizeof outv);
        for (int k = 0; k < 80; ++k) if (str[k] == 0) str[k] = 'a' + (k % 20);       // no stray NULs: the zeros below are placed deliberately
        str[79] = 0;
        if (c.rng.below(5) == 0) str[0] = 0;                                         // empty string
        else if (c.rng.below(3) == 0) str[1 + c.rng.below(30)] = 0;                  // short string
        for (int k = 0; k < 6; ++k) if (c.rng.below(3) == 0) str[c.rng.below(20)] = ',';
        lab::Both(c, sc, c.rng.u32(), [&] { return original(str, outv); }, [&] { return h2::impl::FUN_00531390((const char*)str, (uint32_t*)outv); });
    }
}
