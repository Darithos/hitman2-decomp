// Differential test: FUN_00598b60 (0x00598B60, thiscall, RET 8): [this+8] = a2, [this+4] = a1, call 0x00598B90(this) (mocked: __thiscall, no stack argument, plain RET; the logged ECX
// proves the receiver), byte [this+0x10] = 1, EAX = this (compared in full, two different `this` blocks).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598b60.cpp"

LAB_TEST(0x00598B60, 34, FUN_00598b60) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00598B60;
    lab::CallMocks cm;
    cm.mock(0x00598B90, (void*)&lab::MockU32<0x00598B90>::fn);
    cm.sites({0x00598B73});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00598b60(self, nullptr, a1, a2); });
    }
}
