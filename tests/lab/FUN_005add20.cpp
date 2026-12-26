// Differential test: FUN_005add20 (0x005ADD20) against the original code. __thiscall, one stack argument (flags, bit 0 tested), RET 4; EAX = this. The allocator pointer global 0x006A8C58
// (reached through the .rdata constant 0x006643CC) is a pointer fixture switched per iteration between a mock allocator object (slot 3, one stack argument, RET 4) and null (then the CRT free
// 0x005A0D12, a cdecl mock with one argument, is called: sites 0x005ADD44 and 0x005ADD6A).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005add20.cpp"

namespace {
uint32_t __cdecl srh_dd20_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005ADD20, 88, FUN_005add20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ADD20;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&srh_dd20_Free);
    cm.sites({0x005ADD44, 0x005ADD6A});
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
        if (c.rng.coin()) lab::put32(self, 4, 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005add20(self, nullptr, a1); });
    }
}
