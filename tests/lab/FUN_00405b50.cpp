// Differential test: FUN_00405b50 (0x00405B50) against the original code. The notifier 0x00405780 (__thiscall, RET 8) is mocked (logs ECX, the label address and the argument).
// The (unaligned) dword at this+0xFB equals the argument about half of the time (return = the argument on that path), differs in one bit sometimes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00405b50.cpp"

LAB_TEST(0x00405B50, 32, FUN_00405b50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00405B50;
    lab::CallMocks cm;
    cm.mock(0x00405780, (void*)&lab::MockU32<0x00405780, uint32_t, uint32_t>::fn);
    cm.sites({0x00405B68});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: case 1: lab::put32(self, 0xFB, arg); break;
            case 2: lab::put32(self, 0xFB, arg ^ (1u << c.rng.below(32))); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00405b50(self, nullptr, arg); });
    }
}
