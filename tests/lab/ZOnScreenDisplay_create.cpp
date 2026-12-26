// Differential test: ZOnScreenDisplay_create (0x00563C80) against the original code. The allocators 0x0043EE60 (cdecl, 2 args) / 0x0043EE00 (cdecl, 1 arg) and the constructor 0x00561860
// (thiscall, 3 stack args, RET 12) are mocked; the allocators return 0 about half of the time, the constructor mock returns a random value in EAX (the real one returns this:
// a version that returned the allocation result instead of the constructor result would differ). ECX and EDX at entry are random and reach the constructor as its 2nd/3rd
// argument (swapping them would show in the call log). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_create.cpp"

namespace {
uint32_t __cdecl AllocTag(uint32_t n, uint32_t tag) {
    lab::rec(0x0043EE60, nullptr, n, tag);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __cdecl AllocDef(uint32_t n) {
    lab::rec(0x0043EE00, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00563C80, 182, ZOnScreenDisplay_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00563C80;
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&AllocTag);
    cm.mock(0x0043EE00, (void*)&AllocDef);
    cm.mock(0x00561860, (void*)&lab::MockU32<0x00561860, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00563CAA, 0x00563CCB, 0x00563CE8, 0x00563D09});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    for (int i = 0; i < 4000; ++i) {
        const uint32_t e = c.rng.u32(), d = c.rng.u32(), a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.u32() & 3) == 0 ? 0u : c.rng.u32();      // 0 = default allocator
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, d, a1, a2); }, [&] { return h2::impl::ZOnScreenDisplay_create(e, d, a1, a2); });
    }
}
