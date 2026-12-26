// Differential test: FUN_0041b8b0 (0x0041B8B0) against the original code: locked wrapper of 0x0041A9D0 returning AL of the callee and bits 8..31 of the UNLOCK call's EAX.
//   Slots 57 (lock) / 56 (unlock) mocked (no stack arguments; the real targets are plain `ret`, the unlock one leaves the API's EAX), 0x0041A9D0 (__thiscall, RET 4) mocked at its call
//   site with a random full EAX (its bits 8..31 must NOT reach the result). The full 32-bit EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b8b0.cpp"

LAB_TEST(0x0041B8B0, 43, FUN_0041b8b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041B8B0;
    lab::CallMocks cm;
    cm.mock(0x0041A9D0, (void*)&lab::MockU32<0x0041A9D0, uint32_t>::fn);
    cm.sites({0x0041B8C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(57, (void*)&lab::MockU32<57>::fn);
    vt.set(56, (void*)&lab::MockU32<56>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0041b8b0(self, nullptr, p); });
    }
}
