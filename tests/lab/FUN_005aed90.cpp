// Differential test: FUN_005aed90 (0x005AED90, __thiscall, two stack arguments, RET 8). 0x005ADEC0 (__thiscall, one stack argument, RET 4; call site 0x005AEDBB) is mocked: it logs ECX and the
// argument and returns a pointer into a mock buffer (the original then stores through r + [this+0x18]*4 - 8, with the count +0x18 kept in 0..6). The flag +0x14 is zero or non-zero; the stored
// max (+0x20) and min (+0x1C) are steered below / equal to / above the value (including the signed extremes) so that each of the four compare outcomes happens. EAX = the mock's result, in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005aed90.cpp"

LAB_TEST(0x005AED90, 60, FUN_005aed90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    const Fn original = (Fn)0x005AED90;
    lab::CallMocks cm;
    cm.mock(0x005ADEC0, (void*)&lab::MockPtr<0x005ADEC0, uint32_t>::fn);
    cm.sites({0x005AEDBB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t buf[0x40];
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(buf + 0x10);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    static const int32_t ext[] = {0, 1, -1, 0x7FFFFFFF, (int32_t)0x80000000, 5, -5};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::put32(self, 0x18, c.rng.below(7));
        if (c.rng.below(4) == 0) lab::put32(self, 0x14, 0);
        const uint32_t a1 = c.rng.u32();
        const int32_t v = c.rng.below(3) == 0 ? (int32_t)c.rng.u32() : ext[c.rng.below(sizeof ext / sizeof ext[0])];
        auto nearV = [&](uint32_t pick) -> int32_t {
            switch (pick) {
                case 0: return v;
                case 1: return (int32_t)((uint32_t)v + 1u);
                case 2: return (int32_t)((uint32_t)v - 1u);
                default: return (int32_t)c.rng.u32();
            }
        };
        lab::put32(self, 0x20, (uint32_t)nearV(c.rng.below(4)));
        lab::put32(self, 0x1C, (uint32_t)nearV(c.rng.below(4)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, v); }, [&] { return h2::impl::FUN_005aed90(self, nullptr, a1, v); });
    }
}
