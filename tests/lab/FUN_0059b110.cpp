// Differential test: FUN_0059b110 (0x0059B110, __thiscall, one stack argument, RET 4) against the original code. The count is clamped (signed compare against 0xFFFF; boundary values 0xFFFF,
// 0x10000, 0x7FFFFFFF, negatives, 0 are driven), stored as a word at +0x4F, and 0x004DFA10 (__cdecl, one argument; site 0x0059B12E) is called with word*0x15; its random full EAX is stored at +0x93.
// 0x0059D500 (__thiscall, two stack arguments, RET 8; site 0x0059B142) returns a random full EAX which must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059b110.cpp"

namespace {
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059B110, 59, FUN_0059b110) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0059B110;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x0059D500, (void*)&lab::MockU32<0x0059D500, uint32_t, uint32_t>::fn);
    cm.sites({0x0059B12E, 0x0059B142});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const int32_t special[] = {0, 1, 0xFFFE, 0xFFFF, 0x10000, 0x10001, 0x7FFFFFFF, -1, (int32_t)0x80000000, -0x10000, 0x18000};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int32_t n = (c.rng.below(2) == 0) ? special[c.rng.below(sizeof special / sizeof special[0])] : (int32_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_0059b110(self, nullptr, n); });
    }
}
