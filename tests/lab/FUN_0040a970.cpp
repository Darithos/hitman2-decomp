// Differential test: FUN_0040a970 (0x0040A970, __thiscall, two stack arguments, RET 8, EAX = this). 0x0040AAB0 and 0x0040AAE0 (__thiscall, one stack arg, RET 4) and 0x004DFA10 (__cdecl, one arg,
// plain RET; returns a destination block, logs the requested size) are mocked. a1 is null in a quarter of the cases; a2[0] points at a NUL-terminated string of 0..20 random non-zero
// bytes (null in a quarter of the cases); a2[+0x10] is random. The header fields, the destination block and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040a970.cpp"

namespace {
alignas(16) uint8_t g_dst[0x40];
uint32_t __cdecl TA970_M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (uint32_t)(uintptr_t)g_dst;
}
} // namespace

LAB_TEST(0x0040A970, 125, FUN_0040a970) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0040A970;
    lab::CallMocks cm;
    cm.mock(0x0040AAB0, (void*)&lab::MockU32<0x0040AAB0, uint32_t>::fn);
    cm.mock(0x0040AAE0, (void*)&lab::MockU32<0x0040AAE0, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&TA970_M4DFA10);
    cm.sites({0x0040A9A5, 0x0040A9E0, 0x0040A9BF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], a1b[0x20], a2[0x20], str[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1b, sizeof a1b);
    sc.add(a2, sizeof a2);
    sc.add(str, sizeof str);
    sc.add(g_dst, sizeof g_dst);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1b, sizeof a1b);
        lab::fill(c.rng, a2, sizeof a2);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        const uint32_t len = c.rng.below(21);
        for (uint32_t j = 0; j < sizeof str; ++j) str[j] = (uint8_t)(1 + c.rng.below(255));
        str[len] = 0;
        lab::putp(a2, 0, c.rng.below(4) == 0 ? nullptr : (void*)str);
        void* const a1 = c.rng.below(4) == 0 ? nullptr : (void*)a1b;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0040a970(self, nullptr, a1, a2); });
    }
}
