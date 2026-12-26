// Differential test: FUN_0042a9b0 (0x0042A9B0) against the original code. __thiscall, two stack arguments (RET 8). Three direct callees, each mocked with the RET count read from its asm:
// 0x0042A870 (RET 8, two arguments (a1, key); mocked at 0x0042A9BF, result zero about half of the time), 0x0042A710 (RET 4, ECX = a2, argument a1; at 0x0042A9D1) and 0x004724A0 (RET 4, ECX = a2,
// argument = the lookup result; at 0x0042A9D9). EAX = a2 on the success path and exactly 0 when [this+4] is 0 or the lookup returns 0. The key at this+4 is zero about a quarter of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042a9b0.cpp"

LAB_TEST(0x0042A9B0, 60, FUN_0042a9b0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0042A9B0;
    lab::CallMocks cm;
    cm.mock(0x0042A870, (void*)&lab::MockZ<0x0042A870, uint32_t, uint32_t>::fn);
    cm.mock(0x0042A710, (void*)&lab::MockU32<0x0042A710, uint32_t>::fn);
    cm.mock(0x004724A0, (void*)&lab::MockU32<0x004724A0, uint32_t>::fn);
    cm.sites({0x0042A9BF, 0x0042A9D1, 0x0042A9D9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        if (c.rng.below(4) == 0) lab::put32(self, 4, 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, obj); }, [&] { return h2::impl::FUN_0042a9b0(self, nullptr, a1, obj); });
    }
}
