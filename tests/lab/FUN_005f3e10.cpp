// Differential test: FUN_005f3e10 (0x005F3E10) against the original code (constructor: base constructor 0x005F97D0 through a mock, then field writes; returns this). The base call is mocked at its site
// 0x005F3E13 (ECX and nothing else logged); the post-state of the whole object and EAX = this (full) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f3e10.cpp"

LAB_TEST(0x005F3E10, 29, FUN_005f3e10) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F3E10;
    lab::CallMocks cm;
    cm.mock(0x005F97D0, (void*)&lab::MockU32<0x005F97D0>::fn);
    cm.sites({0x005F3E13});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + sizeof self - 0x40, 0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f3e10(self, nullptr); });
    }
}
