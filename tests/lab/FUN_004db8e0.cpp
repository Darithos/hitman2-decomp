// Differential test: FUN_004db8e0 (0x004DB8E0) against the original code. True register convention: ECX = i, EDX = j, two stack arguments (RET 8), so the original is called as a
// __fastcall(i, j, a1, a2). The callee 0x004DB7D0 (ECX, EDX inputs, three stack arguments, RET 0xC; mocked at its site 0x004DB901) is a __fastcall mock that logs both registers and
// the three stack arguments and returns a scripted full EAX. i and j index a table of 0x34-byte records (the dwords at +0x30 are read).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004db8e0.cpp"

namespace {
uint32_t __fastcall M4DB7D0(uint32_t ecx, uint32_t edx, uint32_t x, uint32_t y, uint32_t z) {
    lab::rec(0x004DB7D0, (const void*)(uintptr_t)ecx, edx, x, y, z);
    return lab::ret32();
}
}

LAB_TEST(0x004DB8E0, 41, FUN_004db8e0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004DB8E0;
    lab::CallMocks cm;
    cm.mock(0x004DB7D0, (void*)&M4DB7D0);
    cm.sites({0x004DB901});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t tab[0x34 * 8];
    lab::Scene sc;
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t pi = c.rng.below(8), pj = c.rng.below(8);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (uint32_t)(uintptr_t)tab;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pi, pj, a1, a2); }, [&] { return h2::impl::FUN_004db8e0(pi, pj, a1, a2); });
    }
}
