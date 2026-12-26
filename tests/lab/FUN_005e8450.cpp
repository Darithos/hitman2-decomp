// Differential test: FUN_005e8450 (0x005E8450) against the original code: __thiscall (this, name), RET 4. A table of 16-bit string ids ([this+6] -> words, count = word at this+4) with a parallel value
// table ([this+0xA] -> dwords) and a string pool object in [this+0xE]: for each id the pool lookup 0x005E9420 (__thiscall, ONE stack argument = the id, RET 4 via `jmp 0x005E9390`, mocked at 0x005E846F)
// gives a string pointer, 0x00619070 (__cdecl, two arguments: the string and `name`, mocked at 0x005E8475) compares: 0 = equal (random, about a third of the calls) -> EAX = values[i], else the next one;
// no match -> 0xFFFFFFFF. Counts 0..5; the loop's `jl` bound is the zero-extended word, so counts above 0x7FFF are not special.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e8450.cpp"

namespace {
uint32_t __cdecl M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
}

LAB_TEST(0x005E8450, 79, FUN_005e8450) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E8450;
    lab::CallMocks cm;
    cm.mock(0x005E9420, (void*)&lab::MockU32<0x005E9420, uint32_t>::fn);
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x005E846F, 0x005E8475});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t ids[0x20];
    alignas(16) uint8_t vals[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ids, sizeof ids);
    sc.add(vals, sizeof vals);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ids, sizeof ids);
        lab::fill(c.rng, vals, sizeof vals);
        lab::put32(self, 4, c.rng.below(6) | (c.rng.u32() & 0xFFFF0000u));      // the word at +4 is the count; the high half belongs to the pointer at +6
        lab::putp(self, 6, ids);
        lab::putp(self, 0xA, vals);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::FUN_005e8450(self, nullptr, name); });
    }
}
