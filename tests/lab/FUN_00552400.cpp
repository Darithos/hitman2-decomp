// Differential test: FUN_00552400 (0x00552400) against the original code. The callee 0x0054C6C0 (__thiscall, RET 4, logs ECX and the key) is mocked and returns a random full EAX, of which
// the original keeps bits 8..31 (`xor al,al`); the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00552400.cpp"

LAB_TEST(0x00552400, 15, FUN_00552400) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00552400;
    lab::CallMocks cm;
    cm.mock(0x0054C6C0, (void*)&lab::MockU32<0x0054C6C0, uint32_t>::fn);
    cm.sites({0x00552405});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_00552400(self, nullptr, key); });
    }
}
