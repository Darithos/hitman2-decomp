// Differential test: FUN_005f23d0 (0x005F23D0, constructor) against the original code. __thiscall, no stack argument, plain RET. The base constructor 0x005ECB70 (__thiscall, plain RET, reads
// ECX) is mocked at its call site (0x005F23D3); the call log records ECX. EAX = this is compared in full; [this] is written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f23d0.cpp"

LAB_TEST(0x005F23D0, 18, FUN_005f23d0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F23D0;
    lab::CallMocks cm;
    cm.mock(0x005ECB70, (void*)&lab::MockU32<0x005ECB70>::fn);          // __thiscall, plain RET
    cm.sites({0x005F23D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f23d0(self, nullptr); });
    }
}
