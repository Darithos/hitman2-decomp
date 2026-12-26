// Differential test: ZCar_vf198 (0x005904B0) against the original code. The three calls (0x005904B3, 0x005904BA, 0x005904C1) and the tail jump 0x005904C9 -> 0x00591260 are mocked
// (all __thiscall without stack args): they log `this` and return a random full EAX; the original's EAX is the last callee's, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZCar_vf198.cpp"

LAB_TEST(0x005904B0, 30, ZCar_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005904B0;
    lab::CallMocks cm;
    cm.mock(0x005958D0, (void*)&lab::MockU32<0x005958D0>::fn);
    cm.mock(0x00590F90, (void*)&lab::MockU32<0x00590F90>::fn);
    cm.mock(0x005912F0, (void*)&lab::MockU32<0x005912F0>::fn);
    cm.mock(0x00591260, (void*)&lab::MockU32<0x00591260>::fn);
    cm.sites({0x005904B3, 0x005904BA, 0x005904C1, 0x005904C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCar_vf198(self, nullptr); });
    }
}
