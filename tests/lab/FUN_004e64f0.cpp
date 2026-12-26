// Differential test: FUN_004e64f0 (0x004E64F0, __thiscall, one stack argument, RET 4) against the original code. The 12 bytes at the argument are copied to this+0x13B..0x143, then
// 0x004E5490 (__thiscall, no stack argument, RET 0; mocked at the call site 0x004E650E) returns a random full EAX that must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004e64f0.cpp"

LAB_TEST(0x004E64F0, 38, FUN_004e64f0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004E64F0;
    lab::CallMocks cm;
    cm.mock(0x004E5490, (void*)&lab::MockU32<0x004E5490>::fn);
    cm.sites({0x004E650E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180], vec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(vec, sizeof vec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, vec, sizeof vec);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, vec); }, [&] { return h2::impl::FUN_004e64f0(self, nullptr, vec); });
    }
}
