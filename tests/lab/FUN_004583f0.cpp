// Differential test: FUN_004583f0 (0x004583F0, __thiscall constructor, two stack arguments, RET 8) against the original code. 0x00457BA0 (RET 8) and the three 0x00457A90 calls (no stack
// arguments) are mocked (log ECX and the arguments). EAX = this compared in full; post-state of two different `this` blocks (the vtable store).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004583f0.cpp"

LAB_TEST(0x004583F0, 65, FUN_004583f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004583F0;
    lab::CallMocks cm;
    cm.mock(0x00457BA0, (void*)&lab::MockU32<0x00457BA0, uint32_t, uint32_t>::fn);
    cm.mock(0x00457A90, (void*)&lab::MockU32<0x00457A90>::fn);
    cm.sites({0x004583FF, 0x0045840A, 0x00458415, 0x00458420});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x210];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004583f0(self, nullptr, a1, a2); });
    }
}
