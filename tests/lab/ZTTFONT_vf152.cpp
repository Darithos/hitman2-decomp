// Differential test: ZTTFONT_vf152 (0x004C3CF0) against the original code. Lab v2: both direct callees are mocked:
//   0x004C3ED0  __fastcall-style (ECX = a, EDX = 0x10, plain RET: `rol ecx,cl`): the mock logs both register arguments and returns a scripted full EAX (the real one rotates by 16)
//   0x005A277A  __cdecl (key*, base, count, size, compare): the mock logs the key VALUE (the pointer is the callee-side address of the caller's own stack slot and differs between
//               the two runs), base, count, size and the compare routine address, and returns a pointer to one of the 8-byte records of a test table, or 0 about half of the time
// The original's EAX is the record's second dword (full) or 0. Fields the original reads AFTER the first call (+0xA4, +0x9C, [+0x9C]+0x10) are rewritten by the 0x004C3ED0 mock.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTTFONT_vf152.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_sub = nullptr;
uint8_t (*g_table)[8] = nullptr;
uint32_t __fastcall MockZTTFONT_4C3ED0(uint32_t a, uint32_t shift) {
    lab::rec(0x004C3ED0, nullptr, a, shift);
    if (lab::ret32() & 1) lab::put32(g_self, 0xA4, lab::ret32());              // fields read after the call
    if (lab::ret32() & 1) lab::put32(g_sub, 0x10, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MockZTTFONT_5A277A(uint32_t* key, uint32_t base, uint32_t count, uint32_t size, uint32_t cmp) {
    lab::rec(0x005A277A, nullptr, *key, base, count, size, cmp);
    const uint32_t r = lab::ret32();
    if (r & 1) return 0;
    return (uint32_t)(uintptr_t)g_table[(r >> 4) % 6];
}
} // namespace

LAB_TEST(0x004C3CF0, 78, ZTTFONT_vf152) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C3CF0;
    lab::CallMocks cm;
    cm.mock(0x004C3ED0, (void*)&MockZTTFONT_4C3ED0);
    cm.mock(0x005A277A, (void*)&MockZTTFONT_5A277A);
    cm.sites({0x004C3CFC, 0x004C3D26});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0xB0], sub[0x40];
    alignas(16) uint8_t table[6][8];
    g_self = self;
    g_sub = sub;
    g_table = table;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(table, sizeof table);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, table, sizeof table);
        lab::putp(self, 0x9C, sub);
        lab::put32(self, 0xA4, (c.rng.u32() & 1) ? (uint32_t)(uintptr_t)table : c.rng.u32());
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        if ((i & 7) == 0) { a = 0; b = 0; }
        if ((i & 7) == 1) { a = 0x0001FFFFu; b = 0xFFFFFFFFu; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZTTFONT_vf152(self, nullptr, a, b); });
    }
}
