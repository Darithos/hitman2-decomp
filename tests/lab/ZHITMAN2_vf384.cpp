// Differential test: ZHITMAN2_vf384 (0x00521440) against the original code. The allocator 0x004DFA10 (cdecl, 1 arg) and the constructor 0x0052B2A0 (thiscall, 2 stack args, RET 8)
// are mocked; the allocator returns 0 about half of the time, the constructor mock returns a random value in EAX (the real one returns this: a version that returned the
// allocation result instead of the constructor result would differ). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf384.cpp"

namespace {
uint32_t __cdecl Alloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00521440, 98, ZHITMAN2_vf384) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00521440;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&Alloc);
    cm.mock(0x0052B2A0, (void*)&lab::MockU32<0x0052B2A0, uint32_t, uint32_t>::fn);
    cm.sites({0x0052145E, 0x0052147B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    for (int i = 0; i < 4000; ++i) {
        void* const self = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32() | 0x10000u));     // only passed on (never dereferenced)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf384(self, nullptr); });
    }
}
