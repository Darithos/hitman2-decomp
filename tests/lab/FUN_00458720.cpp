// Differential test: FUN_00458720 (0x00458720, __thiscall constructor, two stack arguments, RET 8) against the original code. 0x00457BA0 (RET 8) and the three 0x00457860 calls (no stack
// arguments) are mocked (log ECX and the arguments). EAX = this compared in full; post-state of two different `this` blocks (vtable store, cleared +0x1C).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00458720.cpp"

LAB_TEST(0x00458720, 69, FUN_00458720) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00458720;
    lab::CallMocks cm;
    cm.mock(0x00457BA0, (void*)&lab::MockU32<0x00457BA0, uint32_t, uint32_t>::fn);
    cm.mock(0x00457860, (void*)&lab::MockU32<0x00457860>::fn);
    cm.sites({0x0045872F, 0x00458737, 0x00458742, 0x0045874D});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00458720(self, nullptr, a1, a2); });
    }
}
