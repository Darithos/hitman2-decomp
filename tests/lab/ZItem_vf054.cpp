// Differential test: ZItem_vf054 (0x004793A0) against the original code. A bare `jmp 0x004749b0` (callee RET 0x1C = seven stack arguments): the site is rewritten to a mock
// that logs ECX and all seven arguments and returns a scripted full EAX. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf054.cpp"

LAB_TEST(0x004793A0, 5, ZItem_vf054) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004793A0;
    lab::CallMocks cm;
    cm.mock(0x004749B0, (void*)&lab::MockU32<0x004749B0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004793A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a[7];
        for (auto& x : a) x = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); },
                  [&] { return h2::impl::ZItem_vf054(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
}
