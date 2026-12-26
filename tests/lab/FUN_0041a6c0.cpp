// Differential test: FUN_0041a6c0 (0x0041A6C0, __thiscall, one stack argument, RET 4). 0x005B9410 (thiscall on each element, one arg) is mocked with a bool result (MockOne: 0/1). Element
// pointers are either null or point at small blocks; the count n is 0..7. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a6c0.cpp"

LAB_TEST(0x0041A6C0, 65, FUN_0041a6c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041A6C0;
    lab::CallMocks cm;
    cm.mock(0x005B9410, (void*)&lab::MockOne<0x005B9410, uint32_t>::fn);
    cm.sites({0x0041A6DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t el[8][16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 8; ++k) sc.add(el[k], sizeof el[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 8; ++k) lab::fill(c.rng, el[k], sizeof el[k]);
        const uint32_t n = c.rng.below(8);
        lab::put32(self, 0x45, n);
        for (uint32_t k = 0; k < 8; ++k) lab::putp(self, 0x35 + 4 * k, c.rng.below(3) == 0 ? nullptr : (void*)el[k]);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0041a6c0(self, nullptr, a); });
    }
}
