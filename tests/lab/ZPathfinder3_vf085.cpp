// Differential test: ZPathfinder3_vf085 (0x00598CC0) against the original code: `push 0; call 0x00598CD0; ret`. The callee (thiscall, ONE stack argument, RET 4) is mocked at its call site
// 0x00598CC2: it logs `this` and the argument (must be 0) and returns a random full EAX, which the wrapper must return unchanged (full 32 bits compared). The real callee overwrites EAX
// completely on every path (see the header), so the mock always writes EAX too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf085.cpp"

LAB_TEST(0x00598CC0, 8, ZPathfinder3_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598CC0;
    lab::CallMocks cm;
    cm.mock(0x00598CD0, (void*)&lab::MockU32<0x00598CD0, uint32_t>::fn);
    cm.sites({0x00598CC2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPathfinder3_vf085(self, nullptr); });
    }
}
