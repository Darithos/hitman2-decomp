// Differential test: ZHITMAN2_vf382 (0x005213D0) against the original code. The allocator 0x004DFA10 (cdecl, 1 arg; 0 about half of the time) and the constructor 0x0052A350
// (thiscall, 2 stack args, RET 8; random result in EAX: a version returning the allocation result instead of the constructor result differs) are mocked. The MSVC 6 exception
// frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf382.cpp"

namespace {
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x005213D0, 98, ZHITMAN2_vf382) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005213D0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x0052A350, (void*)&lab::MockU32<0x0052A350, uint32_t, uint32_t>::fn);
    cm.sites({0x005213EE, 0x0052140B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    for (int i = 0; i < 4000; ++i) {
        void* const self = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // `this` is only passed on, never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf382(self, nullptr); });
    }
}
