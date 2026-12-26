// Differential test: FUN_004298d0 (0x004298D0, __thiscall(a1, a2), RET 8) against the original code. The two helpers 0x00429C90 and 0x00429DA0 (__thiscall, RET 12, three stack arguments
// a1, a2, 0) are mocked with random full-EAX results (bit 0 and the upper 24 bits random), so the function's partial-AL result (upper bits = the last helper's result) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004298d0.cpp"

LAB_TEST(0x004298D0, 68, FUN_004298d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004298D0;
    lab::CallMocks cm;
    cm.mock(0x00429C90, (void*)&lab::MockU32<0x00429C90, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00429DA0, (void*)&lab::MockU32<0x00429DA0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004298E4, 0x004298FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004298d0(self, nullptr, a1, a2); });
    }
}
