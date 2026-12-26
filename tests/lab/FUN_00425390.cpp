// Differential test: FUN_00425390 (0x00425390) against the original code (__thiscall, one ignored stack argument, RET 4). this->0x18 is driven around the 200 threshold (199, 200 -> n=200/201,
// 0xFFFFFFFF wraps to 0, random) and the flag byte this+0x28 both ways (non-zero values with AL replaced in EAX). The callee 0x00425850 (__thiscall, no argument, full EAX) is mocked: it logs
// ECX and returns a random EAX. EAX is compared in full (including the AL-only write on the flag path); the counter is compared as post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00425390.cpp"

LAB_TEST(0x00425390, 44, FUN_00425390) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00425390;
    lab::CallMocks cm;
    cm.mock(0x00425850, (void*)&lab::MockU32<0x00425850>::fn);
    cm.sites({0x004253AC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        static const uint32_t cnt[] = {198, 199, 200, 201, 0xFFFFFFFFu, 0, 0xFFFFFF00u, 0x1FF};
        lab::put32(self, 0x18, c.rng.below(4) == 0 ? c.rng.u32() : cnt[c.rng.below(8)]);
        if (c.rng.below(2) == 0) self[0x28] = 0;
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::FUN_00425390(self, nullptr, unused); });
    }
}
