// Differential test: FUN_005e74f0 (0x005E74F0) against the original code (__thiscall, one argument a, RET 4): a == 0 -> [this+0x7A] ; else tail `jmp 0x005E8450` with ECX = this+0x5E and the
// same argument (the callee pops it: RET 4). The tail target (__thiscall, one argument, RET 4, EAX written in full) is mocked at the jmp site 0x005E74FF; its ECX and argument are logged.
// The argument is zero about a third of the time. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e74f0.cpp"

LAB_TEST(0x005E74F0, 26, FUN_005e74f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E74F0;
    lab::CallMocks cm;
    cm.mock(0x005E8450, (void*)&lab::MockU32<0x005E8450, uint32_t>::fn);
    cm.sites({0x005E74FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = (c.rng.below(3) == 0) ? 0u : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005e74f0(self, nullptr, a); });
    }
}
