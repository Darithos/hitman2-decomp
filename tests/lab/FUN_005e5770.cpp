// Differential test: FUN_005e5770 (0x005E5770) against the original code (__thiscall, no argument, plain RET).
//   n = [this+8] - [this+4] + 0x15 ; n += 0x005E5810(this) ; p = [this+0x24] ; if (p) n += 0x005E5A80(p) ; return n
// Both callees are mocked (__thiscall, no stack argument; they log ECX and return random full values) at the call sites 0x005E577D / 0x005E578B. [this+0x24] is null a third of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e5770.cpp"

LAB_TEST(0x005E5770, 39, FUN_005e5770) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E5770;
    lab::CallMocks cm;
    cm.mock(0x005E5810, (void*)&lab::MockU32<0x005E5810>::fn);
    cm.mock(0x005E5A80, (void*)&lab::MockU32<0x005E5A80>::fn);
    cm.sites({0x005E577D, 0x005E578B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        if (c.rng.below(3) == 0) lab::put32(self, 0x24, 0);
        else lab::putp(self, 0x24, inner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e5770(self, nullptr); });
    }
}
