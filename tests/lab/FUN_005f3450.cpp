// Differential test: FUN_005f3450 (0x005F3450) against the original code (constructor: base constructor 0x005ECB70 through a mock, then field writes; returns this). The base call is mocked at its site
// 0x005F3453 (ECX and nothing else logged); the post-state of the whole object and EAX = this (full) are compared. The object is 0xA2A0 bytes: only its first and last 0x40 bytes are randomised.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f3450.cpp"

LAB_TEST(0x005F3450, 39, FUN_005f3450) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F3450;
    lab::CallMocks cm;
    cm.mock(0x005ECB70, (void*)&lab::MockU32<0x005ECB70>::fn);
    cm.sites({0x005F3453});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0xA2A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + sizeof self - 0x40, 0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f3450(self, nullptr); });
    }
}
