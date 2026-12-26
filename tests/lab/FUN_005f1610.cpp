// Differential test: FUN_005f1610 (0x005F1610, constructor) against the original code. __thiscall, one stack argument (RET 4). The base constructor 0x005EC5A0 (__thiscall, RET 4, reads ECX) is
// mocked at its call site (0x005F1618); the call log records ECX and the argument. EAX = this is compared in full; [this] and [this+0x63BD] are written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f1610.cpp"

LAB_TEST(0x005F1610, 35, FUN_005f1610) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F1610;
    lab::CallMocks cm;
    cm.mock(0x005EC5A0, (void*)&lab::MockU32<0x005EC5A0, uint32_t>::fn);   // __thiscall, RET 4
    cm.sites({0x005F1618});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x6400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005f1610(self, nullptr, a); });
    }
}
