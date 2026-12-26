// Differential test: FUN_005e6780 (0x005E6780, __thiscall(str), RET 4, partial EAX on the "kind not 4/5" path: entryEax via lab::EaxThunk). The only call is __strcmpi 0x00619070 (site 0x005E67A0,
// __cdecl, two arguments); the mock returns 0 about a third of the time, else a random non-zero value. Kinds 4, 5 and others, string pointer 0 / non-zero are all driven.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e6780.cpp"

namespace {
uint32_t __cdecl T5E6780Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x005E6780, 115, FUN_005e6780) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005E6780);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&T5E6780Cmp);
    cm.sites({0x005E67A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: self[0x9a] = (self[0x9a] & 0xF0) | 4; break;
            case 1: self[0x9a] = (self[0x9a] & 0xF0) | 5; break;
            default: break;
        }
        if (c.rng.below(4) == 0) h2::wr<uint32_t>(self, 0xe, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t s = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::FUN_005e6780(self, k, s); });
    }
}
