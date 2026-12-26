// Differential test: ZCloth_vf055 (0x00436E20) against the original code. Lab v2: its only call, the cloth draw routine 0x00436E40 (__thiscall, 5 stack dwords, RET 0x14), is mocked.
// The mock logs `this` and all five arguments (a1..a4 in order, then the constant 0 the function adds) and returns a scripted random 32-bit value, which must come back in EAX unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCloth_vf055.cpp"

LAB_TEST(0x00436E20, 30, ZCloth_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x10; EAX = result of the callee
    const Fn original = (Fn)0x00436E20;
    lab::CallMocks cm;
    cm.mock(0x00436E40, (void*)&lab::MockU32<0x00436E40, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00436E36});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                  // two different `this` objects: ECX must be passed on
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();   // distinct values: a swapped / dropped argument shows in the log
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZCloth_vf055(self, nullptr, a1, a2, a3, a4); });
    }
}
