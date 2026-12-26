// Differential test: FUN_005f26a0 (0x005F26A0) against the original code (constructor: base constructor 0x005EC5A0 through a mock, then field writes; returns this). The base call is mocked at its site
// 0x005F26A8 (ECX and the stack argument logged); the post-state of the whole object and EAX = this (full) are compared. The object is 0x63D0 bytes: only its first and last 0x40 bytes are randomised.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f26a0.cpp"

LAB_TEST(0x005F26A0, 45, FUN_005f26a0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F26A0;
    lab::CallMocks cm;
    cm.mock(0x005EC5A0, (void*)&lab::MockU32<0x005EC5A0, uint32_t>::fn);
    cm.sites({0x005F26A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x63D0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + sizeof self - 0x40, 0x40);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f26a0(self, nullptr, a1); });
    }
}
