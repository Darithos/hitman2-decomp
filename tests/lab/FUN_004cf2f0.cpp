// Differential test: FUN_004cf2f0 (0x004CF2F0) against the original code. The callee 0x004CED40 (__thiscall, RET 4, argument 0) is mocked at its call site 0x004CF2F2 with a scripted result
// (g_r, set per case: 0, equal to [other+8], different from it, with random upper bits: the AL-only write shows in bits 8..31); the log records ECX and the argument. `other` is null in some cases.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cf2f0.cpp"

namespace {
uint32_t g_r = 0;
uint32_t __fastcall M4CED40(void* self, void*, uint32_t a) {
    lab::rec(0x004CED40, self, a);
    return g_r;
}
} // namespace

LAB_TEST(0x004CF2F0, 34, FUN_004cf2f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CF2F0;
    lab::CallMocks cm;
    cm.mock(0x004CED40, (void*)&M4CED40);
    cm.sites({0x004CF2F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        const uint32_t o8 = lab::get32(other, 8);
        const uint32_t pick = c.rng.u32();
        switch (pick & 3) {
            case 0: g_r = 0; break;
            case 1: g_r = o8 ? o8 : 0x12345678u; if (!o8) lab::put32(other, 8, g_r); break;      // equal to [other+8]
            case 2: g_r = o8 + 1 + (c.rng.u32() & 0xFF); if (g_r == 0) g_r = 1; break;               // different (non-zero)
            default: g_r = c.rng.u32() | 1u; break;
        }
        const uint32_t oth = (c.rng.u32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, oth); }, [&] { return h2::impl::FUN_004cf2f0(self, nullptr, oth); });
    }
}
