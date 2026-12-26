// Differential test: ZPathfinder3_vf087 (0x00598CA0) against the original code. The only call, 0x0043E7D0 (__thiscall in effect: its callee 0x0043E820 reads ECX; RET 8, two stack args), is mocked:
// the mock logs `this` (so a missing ECX shows up) and both arguments and returns a random full EAX, which must NOT reach EAX (the original does `xor eax,eax` after it): the full EAX must be 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf087.cpp"

LAB_TEST(0x00598CA0, 20, ZPathfinder3_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);    // RET 8
    const Fn original = (Fn)0x00598CA0;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0043E7D0, (void*)&lab::MockU32<0x0043E7D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00598CAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZPathfinder3_vf087(self, nullptr, a, b); });
    }
}
