// Differential test: FUN_0044d300 (0x0044D300), __thiscall without stack argument, no globals. Three paths: free-list stack non-empty ([this+0x30] = 1..4, the stack block at [this+0x48] is compared afterwards),
// the write counter [this+0x34] below the ring size [this+0x1C]-1, and the wrap path that reads the id byte table [this+0x44], calls 0x0044D0F0 (thiscall, one stack argument, RET 4; mocked at 0x0044D337) and masks
// [this+0x3C]. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0044d300.cpp"

LAB_TEST(0x0044D300, 85, FUN_0044d300) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D300;
    lab::CallMocks cm;
    cm.mock(0x0044D0F0, (void*)&lab::MockU32<0x0044D0F0, uint32_t>::fn);
    cm.sites({0x0044D337});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stk[0x20];
    alignas(16) uint8_t bytes[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stk, sizeof stk);
    sc.add(bytes, sizeof bytes);
    static const uint32_t ring[5] = {1, 2, 4, 8, 16};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stk, sizeof stk);
        lab::fill(c.rng, bytes, sizeof bytes);
        const uint32_t size = ring[c.rng.below(5)];
        lab::put32(self, 0x1C, size);
        lab::put32(self, 0x30, c.rng.below(3) == 0 ? 1u + c.rng.below(4) : 0u);
        lab::put32(self, 0x34, c.rng.below(2) == 0 ? size - 1 : c.rng.below(size));
        lab::put32(self, 0x3C, c.rng.below(0x30));
        lab::putp(self, 0x44, bytes);
        lab::putp(self, 0x48, stk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0044d300(self, nullptr); });
    }
}
