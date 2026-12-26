// Differential test: FUN_00427dd0 (0x00427DD0, __thiscall, no stack arguments, plain RET; EAX is a leftover compared in full) against the original code.
// this+0x14 = a pool object {+4: first block address, +0xC: byte size}; the getters 0x005AE000 / 0x00472240 run for real. Mocked at their sites: 0x004DFA10 (__cdecl, 1 argument: returns the
// test's bitmap buffer), 0x004261F0 (__thiscall, 1 argument, RET 4: logs and writes scripted bytes into the bitmap, so bytes are 0 / partial / full), 0x005BA620 (__thiscall, no args) and
// 0x005BDA30 (__cdecl, 1 argument): results scripted (they reach EAX). Sizes 0..40 blocks (+ a remainder) cover bytes = 0..5 and every (n & 7); block flags at +0x3C are random so both branches
// of `test [esi+0x3c],0xc000000` occur.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00427dd0.cpp"

namespace {
alignas(16) static uint8_t g_bits[64];
static uint32_t __cdecl M_4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (uint32_t)(uintptr_t)g_bits;
}
static uint32_t __cdecl M_5BDA30(uint32_t p) {
    lab::rec(0x005BDA30, nullptr, p);
    return lab::ret32();
}
static uint32_t __fastcall M_4261F0(void* self, void*, uint8_t* p) {
    lab::rec(0x004261F0, self, p);
    for (int i = 0; i < 6; ++i) {
        const uint32_t r = lab::ret32();
        if ((r & 3) == 0) p[i] = 0;
        else if ((r & 3) == 1) p[i] = (uint8_t)(r >> 8);
    }
    return lab::ret32();
}
}

LAB_TEST(0x00427DD0, 258, FUN_00427dd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00427DD0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M_4DFA10);
    cm.mock(0x004261F0, (void*)&M_4261F0);
    cm.mock(0x005BA620, (void*)&lab::MockU32<0x005BA620>::fn);
    cm.mock(0x005BDA30, (void*)&M_5BDA30);
    cm.sites({0x00427E02, 0x00427E39, 0x00427E98, 0x00427E9E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t pool[0x20];
    alignas(16) static uint8_t blocks[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(blocks, sizeof blocks);
    sc.add(g_bits, sizeof g_bits);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, blocks, sizeof blocks);
        lab::fill(c.rng, g_bits, sizeof g_bits);
        lab::putp(self, 0x14, pool);
        lab::putp(pool, 4, blocks);
        const uint32_t n = c.rng.below(5) == 0 ? c.rng.below(3) : c.rng.below(41);
        lab::put32(pool, 0xC, n * 0x70 + c.rng.below(0x70));                          // n blocks plus a partial one
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00427dd0(self, nullptr); });
    }
}
