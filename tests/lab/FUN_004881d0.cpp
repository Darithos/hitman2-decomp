// Differential test: FUN_004881d0 (0x004881D0, __thiscall, one stack argument, RET 4) against the original code. One direct callee 0x00488190 (section lookup, RET 4, reads ECX) mocked: returns a
// section number 0..7. The section table at this+0x600 (9 dwords) holds small pool values so the loop's equality exit hits and misses; the item table at +4 is random. EAX (= table value + 1) is
// compared in full, and the whole block (items, boundaries, the 1.0f weight at +0x620+sec*4).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004881d0.cpp"

namespace {
uint32_t __fastcall f81_M190(void* self, void*, uint32_t a) {
    lab::rec(0x00488190, self, a);
    return lab::ret32() % 8u;
}
}

LAB_TEST(0x004881D0, 121, FUN_004881d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004881D0;
    lab::CallMocks cm;
    cm.mock(0x00488190, (void*)&f81_M190);
    cm.sites({0x004881DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t poolN = 1 + c.rng.below(4);
        for (uint32_t k = 0; k < 9; ++k) lab::put32(self, 0x600 + k * 4, c.rng.below(poolN));
        uint32_t idx;
        switch (c.rng.below(3)) {
            case 0: idx = 1 + c.rng.below(5); break;             // equals the boundary + 1 often
            case 1: idx = c.rng.below(0x180); break;
            default: idx = 1 + c.rng.below(poolN); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_004881d0(self, nullptr, idx); });
    }
}
