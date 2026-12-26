// Differential test: CHM2Slider_vf172 (0x005345D0) against the original code. Lab v2: both direct calls are mocked: 0x004B91E0 (base handler, __thiscall, ECX = this, 3 stack args,
// RET 0xC) and 0x005340A0 (member-block handler, __thiscall, ECX = this+0xE9, the same 3 stack args, RET 0xC). The call log compares `this`/ECX, all three arguments in order
// and the order of the calls. EAX = the result of the LAST call (a full random 32-bit value from the second mock), compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_vf172.cpp"

LAB_TEST(0x005345D0, 47, CHM2Slider_vf172) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005345D0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004B91E0, (void*)&lab::MockU32<0x004B91E0, U, U, U>::fn);
    cm.mock(0x005340A0, (void*)&lab::MockU32<0x005340A0, U, U, U>::fn);
    cm.sites({0x005345E5, 0x005345F3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const U a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::CHM2Slider_vf172(self, nullptr, a0, a1, a2); });
    }
}
