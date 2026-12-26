// Differential test: FUN_005d79c0 (0x005D79C0, push onto a growable dword array, __thiscall, one stack argument, RET 4). Allocator 0x005D4FD0 (site 0x005D79DB) and free 0x005F4400
// (site 0x005D7A02) are __cdecl one-argument mocks; the allocator returns a test block. Fields +0x18 data, +0x1c capacity, +0x20 count.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d79c0.cpp"

namespace {
uint8_t* g_t5d79c0_newBuf;
uint32_t __cdecl T5D79C0Alloc(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return (uint32_t)(uintptr_t)g_t5d79c0_newBuf;
}
uint32_t __cdecl T5D79C0Free(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005D79C0, 104, FUN_005d79c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D79C0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&T5D79C0Alloc);
    cm.mock(0x005F4400, (void*)&T5D79C0Free);
    cm.mock(0x005E66D0, (void*)&lab::MockU32<0x005E66D0>::fn);
    cm.sites({0x005D79DB, 0x005D7A02, 0x005D7A1F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t oldBuf[0x80];
    alignas(16) uint8_t newBuf[0x100];
    g_t5d79c0_newBuf = newBuf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldBuf, sizeof oldBuf);
    sc.add(newBuf, sizeof newBuf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldBuf, sizeof oldBuf);
        lab::fill(c.rng, newBuf, sizeof newBuf);
        const uint32_t cap = c.rng.below(8);
        uint32_t cnt;
        switch (c.rng.below(3)) {
            case 0: cnt = cap; break;
            case 1: cnt = cap ? cap - 1 : 0; break;
            default: cnt = c.rng.below(cap + 1); break;
        }
        h2::wr<uint32_t>(self, 0x18, (uint32_t)(uintptr_t)oldBuf);
        h2::wr<uint32_t>(self, 0x1c, cap);
        h2::wr<uint32_t>(self, 0x20, cnt);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005d79c0(self, nullptr, v); });
    }
}
