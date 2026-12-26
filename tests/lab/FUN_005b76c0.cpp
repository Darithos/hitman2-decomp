// Differential test: FUN_005b76c0 (0x005B76C0, __thiscall (flags), RET 4; EAX = this) against the original code. Three releases (this+0xC when non-null, this+4, this when flags & 1), each through
// the allocator object g_pAlloc (0x006A8C58, read through the .rdata constant 0x006643CC): slot 3 (mock, one stack argument) when non-null, else 0x005A0D12 (__cdecl, one argument, mocked at the three
// call sites 0x005B76E4 / 0x005B7703 / 0x005B7729). The allocator pointer is set to the mock object or null per iteration.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b76c0.cpp"

namespace {
uint32_t __cdecl srh_76c0_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B76C0, 119, FUN_005b76c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B76C0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&srh_76c0_Free);
    cm.sites({0x005B76E4, 0x005B7703, 0x005B7729});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::MockVT avt;
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 0xC, 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b76c0(self, nullptr, a1); });
    }
}
