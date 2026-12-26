// Differential test: FUN_005f9580 (0x005F9580, constructor wrapper) against the original code: the initialiser 0x005F9590 (__thiscall, no stack argument, plain RET) is a mock that logs ECX;
// EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9580.cpp"

LAB_TEST(0x005F9580, 12, FUN_005f9580) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F9580;
    lab::CallMocks cm;
    cm.mock(0x005F9590, (void*)&lab::MockU32<0x005F9590>::fn);
    cm.sites({0x005F9583});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9580(self, nullptr); });
    }
}
