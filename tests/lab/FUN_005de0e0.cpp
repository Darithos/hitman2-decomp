// Differential test: FUN_005de0e0 (0x005DE0E0, erase-range / tail move, __thiscall with two stack arguments, RET 8) against the original code. The memmove callee 0x005A1EF0 (call site 0x005DE0FA) is
// mocked as a __cdecl function (dst, src, n): it logs its three arguments and writes scripted bytes at dst (at most 64) so a wrong destination or length shows in the post-state; the
// original re-reads [this+4] after the call, which the test makes visible by letting the mock modify it (so a stale read in the reimplementation is caught). dst is a block of the scene, src a
// plain number, n = [this+4] - src + 1 is driven from 1 up to huge (the mock caps its writes). The dst == src path skips the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de0e0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __cdecl M5A1EF0(uint32_t dst, uint32_t src, uint32_t n) {
    lab::rec(0x005A1EF0, nullptr, dst, src, n);
    uint8_t* d = (uint8_t*)(uintptr_t)dst;
    for (uint32_t i = 0; i < n && i < 64; ++i) d[i] = (uint8_t)lab::ret32();
    if (lab::retBool()) lab::put32(g_self, 4, lab::ret32());     // the callee changes [this+4]: the original reads it again afterwards
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DE0E0, 54, FUN_005de0e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DE0E0;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&M5A1EF0);
    cm.sites({0x005DE0FA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t buf[160];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t dst = (uint32_t)(uintptr_t)buf + c.rng.below(33);
        uint32_t src;
        switch (c.rng.below(5)) {
            case 0: src = dst; break;                                  // equal: nothing happens
            case 1: src = dst + 1 + c.rng.below(40); break;
            case 2: src = dst - 1 - c.rng.below(40); break;
            case 3: src = c.rng.u32(); break;
            default: src = dst + 4; break;
        }
        uint32_t k;                                                    // n = k
        switch (c.rng.below(4)) {
            case 0: k = c.rng.below(65); break;
            case 1: k = 1; break;
            case 2: k = c.rng.u32(); break;
            default: k = c.rng.below(10); break;
        }
        lab::put32(self, 4, src + k - 1u);                             // [this+4] - src + 1 == k
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst, src); }, [&] { return h2::impl::FUN_005de0e0(self, nullptr, dst, src); });
    }
}
