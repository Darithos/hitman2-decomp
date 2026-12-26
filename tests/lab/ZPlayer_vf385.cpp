// Differential test: ZPlayer_vf385 (0x0045F840) against the original code. The allocator 0x004DFA10 (cdecl, 1 arg; returns 0 about half of the time) and the constructor 0x0045B0F0
// (thiscall, 2 stack args, RET 8) are mocked; the constructor mock returns a random value in EAX (the real one returns this, = the allocation result): a version that returned the
// allocation result instead of the constructor result would differ. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf385.cpp"

namespace {
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x0045F840, 95, ZPlayer_vf385) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045F840;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x0045B0F0, (void*)&lab::MockU32<0x0045B0F0, uint32_t, uint32_t>::fn);
    cm.sites({0x0045F85B, 0x0045F878});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf385(self, nullptr); });
    }
}
