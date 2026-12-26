// Differential test: FUN_00406c30 (0x00406C30) against the original code. 0x005B3060 (__thiscall, no argument; ECX = this+0x143) and 0x005B3330 (__thiscall, no argument; its result is returned)
// are mocked. The stack argument is random and unused.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00406c30.cpp"

LAB_TEST(0x00406C30, 25, FUN_00406c30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00406C30;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005B3330, (void*)&lab::MockU32<0x005B3330>::fn);
    cm.sites({0x00406C39, 0x00406C40});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00406c30(self, nullptr, arg); });
    }
}
