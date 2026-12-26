// Differential test: ZSHAPE_vf000 (0x004552B0) against the original code. The only call (0x005BBB50, __thiscall on the this+8 object, RET 4 = one stack arg) is mocked: both
// sides log its `this` (the inner object, which differs between cases) and its argument, and its scripted EAX must come back in full (the original is NOT void).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf000.cpp"

LAB_TEST(0x004552B0, 11, ZSHAPE_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // plain RET, no stack args
    const Fn original = (Fn)0x004552B0;
    lab::CallMocks cm;
    cm.mock(0x005BBB50, (void*)&lab::MockU32<0x005BBB50, uint32_t>::fn);
    cm.sites({0x004552B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t inner[3][0x40];                              // different inner objects: the call's `this` must be the dword at this+8
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& i2 : inner) sc.add(i2, sizeof i2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& i2 : inner) lab::fill(c.rng, i2, sizeof i2);
        lab::putp(self, 8, inner[c.rng.below(3)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSHAPE_vf000(self, nullptr); });
    }
}
