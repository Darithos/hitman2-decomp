// Differential test: FUN_005528e0 (0x005528E0) against the original code. The callee 0x005529D0 (__thiscall, no stack argument, plain RET) is mocked and logs ECX; EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005528e0.cpp"

LAB_TEST(0x005528E0, 12, FUN_005528e0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005528E0;
    lab::CallMocks cm;
    cm.mock(0x005529D0, (void*)&lab::MockU32<0x005529D0>::fn);
    cm.sites({0x005528E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005528e0(self, nullptr); });
    }
}
