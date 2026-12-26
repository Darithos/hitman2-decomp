// Differential test: ZWINOBJ_vf055 (0x004C1050) against the original code: `jmp 0x004BA910` (tail call, E9 site 0x004C1050).
//   0x004BA910 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 4 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of ZWINOBJ_vf055 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf055.cpp"

LAB_TEST(0x004C1050, 5, ZWINOBJ_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C1050;
    lab::CallMocks cm;
    cm.mock(0x004BA910, (void*)&lab::MockU32<0x004BA910, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004C1050});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        const uint32_t a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZWINOBJ_vf055(self, nullptr, a1, a2, a3, a4); });
    }
}
