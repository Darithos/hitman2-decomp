// Differential test: FUN_005b0200 (0x005B0200) against the original code. __thiscall, one stack argument (flags, bit 0 tested), RET 4; EAX = this. The sub-object at this+8 (non-null or null) is destroyed through its slot 0 (one stack argument). The allocator pointer global 0x006A8C58
// (reached through the .rdata constant 0x006643CC) is a pointer fixture switched per iteration between a mock allocator object (slot 3, one stack argument, RET 4) and null (then the CRT free
// 0x005A0D12, a cdecl mock with one argument, is called: sites 0x005B0220 and 0x005B0254).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0200.cpp"

namespace {
uint32_t __cdecl sth_b0200_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B0200, 98, FUN_005b0200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B0200;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&sth_b0200_Free);
    cm.sites({0x005B0220, 0x005B0254});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::MockVT avt;
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t sub[0x40];
    lab::MockVT svt;
    svt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        lab::putp(self, 8, c.rng.coin() ? static_cast<void*>(sub) : nullptr);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(sub, 0, svt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b0200(self, nullptr, a1); });
    }
}
