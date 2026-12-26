// Differential test: FUN_0041a980 (0x0041A980, __thiscall, one stack argument, RET 4). Both allocators are mocked and return a pointer into a record block (lab::g_retPtrs): 0x005A0D7B
// (__cdecl, 1 arg) and 0x005B9C80 (thiscall, ECX = [this+0x31], 1 arg). The flag byte [this+0x30] is 0 / non-zero. EAX (record + 0x10) compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a980.cpp"

namespace {
uint32_t __cdecl M0d7b(uint32_t a) {
    lab::rec(0x005A0D7B, nullptr, a);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x0041A980, 68, FUN_0041a980) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041A980;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&M0d7b);
    cm.mock(0x005B9C80, (void*)&lab::MockPtr<0x005B9C80, uint32_t>::fn);
    cm.sites({0x0041A990, 0x0041A9A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec1[0x40], rec2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec1, sizeof rec1);
    sc.add(rec2, sizeof rec2);
    lab::g_retPtrs = {rec1, rec2};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec1, sizeof rec1);
        lab::fill(c.rng, rec2, sizeof rec2);
        if (c.rng.below(2)) self[0x30] = 0;
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0041a980(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
