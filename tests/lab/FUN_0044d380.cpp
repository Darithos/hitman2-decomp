// Differential test: FUN_0044d380 (0x0044D380) against the original code (__thiscall, no stack argument). r = 0x0044D300(this) (mocked at its call site 0x0044D383: thiscall, logs ECX, returns a
// value chosen by the test: the original uses all of EAX as a dword index, so it is kept in 0..255); then byte[[this+0x44]+[this+0x38]] = r, [this+0x38]++, [[this+0x50]+r*4] = 0, and
// [this+0x38] &= [this+0x1C]-1. EAX = r.
// Everything lives in one arena: the byte buffer pointer, the table pointer and `this` are placed so that the byte store / the dword store alias [this+0x38] and [this+0x1C] in some cases
// (the original re-reads [this+0x38] after the byte store and [this+0x1C] after the stores).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0044d380.cpp"

namespace {
uint32_t g_ret = 0;
uint32_t __fastcall M44D300(void* self, void*) {
    lab::rec(0x0044D300, self);
    return g_ret;
}
} // namespace

LAB_TEST(0x0044D380, 48, FUN_0044d380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D380;
    lab::CallMocks cm;
    cm.mock(0x0044D300, (void*)&M44D300);
    cm.sites({0x0044D383});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x1000];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    uint8_t* const self = arena + 0x800;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t k = c.rng.below(8);
        g_ret = (k == 0) ? 0u : (k == 1) ? 255u : c.rng.below(256);
        const uint32_t idx = c.rng.below(0x40);
        lab::put32(self, 0x38, idx);
        if (c.rng.below(3) == 0) lab::put32(self, 0x1C, 1u << c.rng.below(8));       // typical power-of-two ring size
        uint8_t* buf = arena + 0x100 + 4 * c.rng.below(8);
        uint8_t* tab = arena + 0x400 + 4 * c.rng.below(8);
        switch (c.rng.below(6)) {
            case 0: buf = self + 0x38 - idx; break;                                       // the byte store hits [this+0x38]
            case 1: tab = self + 0x38 - 4 * g_ret; break;                                 // the dword store hits [this+0x38]
            case 2: tab = self + 0x1C - 4 * g_ret; break;                                 // ... hits [this+0x1C]
            case 3: buf = self + 0x1C - idx; break;                                       // the byte store hits [this+0x1C]
            default: break;
        }
        lab::putp(self, 0x44, buf);
        lab::putp(self, 0x50, tab);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0044d380(self, nullptr); });
    }
}
