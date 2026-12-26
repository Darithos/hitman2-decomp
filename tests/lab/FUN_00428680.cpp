// Differential test: FUN_00428680 (0x00428680) against the original code. __thiscall, two stack arguments (RET 8); the direct call 0x004284F0 (__thiscall, RET 8, read in its asm) is mocked at
// 0x0042868F; the mock logs ECX = this and (a1, a2) in call order and returns a random value that the function must NOT return: EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428680.cpp"

LAB_TEST(0x00428680, 26, FUN_00428680) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428680;
    lab::CallMocks cm;
    cm.mock(0x004284F0, (void*)&lab::MockU32<0x004284F0, uint32_t, uint32_t>::fn);
    cm.sites({0x0042868F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00428680(self, nullptr, a1, a2); });
    }
}
