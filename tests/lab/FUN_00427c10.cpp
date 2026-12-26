// Differential test: FUN_00427c10 (0x00427C10), __thiscall, one stack argument (the visitor, RET 4).
// Direct mocks: 0x005AE000 (site 0x00427C1E, thiscall getter) returns the buffer size (0 .. 24 records + a remainder, or bigger values clipped to 3 bitmap bytes);
// 0x004DFA10 (site 0x00427C42, __cdecl allocator; it loads ECX itself) returns the 8-byte bitmap block; 0x004261F0 (site 0x00427C79, thiscall RET 4: this, buf) logs the bitmap as
// the original filled it and then overwrites it with scripted bits; 0x00472240 (sites 0x00427C81 / 0x00427CB9, thiscall getter) returns the record array base.
// Virtual: visitor->vf1 (+0x04, 1 arg) logs the root; the root's +0x54 object X: vf21 (+0x54, 1 arg) logs and rewrites the cursor (a record of the array or 0: rule (z), the loop ends by the
// mock's write). Records (24 x 0x70 bytes): +0x3C flag bit 0x4000000 random, +0x50 parent (0, node N1 -> 0 / N2, node N2), +0x54 (0 or X); X: +8 the first cursor, +0xC -> F with the
// flags dword at F+0x23 (bit 0x100000 random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00427c10.cpp"

namespace {
alignas(16) uint8_t g7_self[0x20], g7_o14[0x20], g7_vis[0x10], g7_buf[8], g7_recs[24 * 0x70], g7_n1[0x70], g7_n2[0x70], g7_x[0x20], g7_f[0x40];
lab::MockVT g7_visvt, g7_xvt;
uint32_t g7_total = 0, g7_nb = 0;
uint32_t g7_cur(uint32_t k) { return (uint32_t)(uintptr_t)g7_recs + k * 0x70; }
uint32_t __fastcall g7_M000(void* self, void*) { lab::rec(0x005AE000u, self); return g7_total; }
uint8_t* __cdecl g7_MFA10(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); return g7_buf; }
uint32_t __fastcall g7_M61F0(void* self, void*, uint8_t* b) {
    lab::rec(0x004261F0u, self, b, b[0], b[1], b[2]);
    for (uint32_t i = 0; i < g7_nb && i < 3; ++i) {
        const uint32_t k = lab::ret32() & 3;
        b[i] = k == 0 ? 0 : k == 1 ? 0xFF : (uint8_t)lab::ret32();
    }
    return lab::ret32();
}
uint32_t __fastcall g7_M2240(void* self, void*) { lab::rec(0x00472240u, self); return (uint32_t)(uintptr_t)g7_recs; }
uint32_t __fastcall g7_V21(void* self, void*, uint32_t* cur) {
    lab::rec(21u, self, *cur);
    *cur = (lab::ret32() & 1) ? 0u : g7_cur(lab::ret32() % 24);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00427C10, 437, FUN_00427c10) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00427C10;
    lab::CallMocks cm;
    cm.mock(0x005AE000, (void*)&g7_M000);
    cm.mock(0x004DFA10, (void*)&g7_MFA10);
    cm.mock(0x004261F0, (void*)&g7_M61F0);
    cm.mock(0x00472240, (void*)&g7_M2240);
    cm.sites({0x00427C1E, 0x00427C42, 0x00427C79, 0x00427C81, 0x00427CB9});
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    g7_visvt.set(1, (void*)&lab::MockU32<1u, uint32_t>::fn);
    g7_xvt.set(21, (void*)&g7_V21);
    lab::Scene sc;
    sc.add(g7_self, sizeof g7_self);
    sc.add(g7_o14, sizeof g7_o14);
    sc.add(g7_vis, sizeof g7_vis);
    sc.add(g7_buf, sizeof g7_buf);
    sc.add(g7_recs, sizeof g7_recs);
    sc.add(g7_n1, sizeof g7_n1);
    sc.add(g7_n2, sizeof g7_n2);
    sc.add(g7_x, sizeof g7_x);
    sc.add(g7_f, sizeof g7_f);
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, g7_self, sizeof g7_self);
        lab::fill(c.rng, g7_o14, sizeof g7_o14);
        lab::fill(c.rng, g7_vis, sizeof g7_vis);
        lab::fill(c.rng, g7_buf, sizeof g7_buf);
        lab::fill(c.rng, g7_recs, sizeof g7_recs);
        lab::fill(c.rng, g7_n1, sizeof g7_n1);
        lab::fill(c.rng, g7_n2, sizeof g7_n2);
        lab::fill(c.rng, g7_x, sizeof g7_x);
        lab::fill(c.rng, g7_f, sizeof g7_f);
        lab::putp(g7_self, 0x14, g7_o14);
        lab::putp(g7_vis, 0, g7_visvt.slot);
        lab::putp(g7_x, 0, g7_xvt.slot);
        lab::putp(g7_x, 0xC, g7_f);
        lab::put32(g7_x, 8, c.rng.below(3) == 0 ? 0u : g7_cur(c.rng.below(24)));
        lab::put32(g7_f, 0x23, c.rng.coin() ? (c.rng.u32() | 0x100000u) : (c.rng.u32() & ~0x100000u));
        lab::putp(g7_n1, 0x50, c.rng.coin() ? nullptr : g7_n2);
        lab::putp(g7_n2, 0x50, nullptr);
        lab::putp(g7_n1, 0x54, c.rng.below(4) == 0 ? nullptr : g7_x);
        lab::putp(g7_n2, 0x54, c.rng.below(4) == 0 ? nullptr : g7_x);
        for (uint32_t k = 0; k < 24; ++k) {
            uint8_t* r = g7_recs + k * 0x70;
            lab::put32(r, 0x3C, c.rng.below(3) == 0 ? (c.rng.u32() | 0x4000000u) : (c.rng.u32() & ~0x4000000u));
            const uint32_t pk = c.rng.below(4);
            lab::putp(r, 0x50, pk == 0 ? (void*)g7_n1 : pk == 1 ? (void*)g7_n2 : nullptr);
            lab::putp(r, 0x54, c.rng.below(4) == 0 ? nullptr : g7_x);
        }
        const uint32_t n = c.rng.below(25);
        g7_total = c.rng.below(8) == 0 ? n * 0x70 : n * 0x70 + c.rng.below(0x70);
        g7_nb = (n + 7) >> 3;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g7_self, g7_vis); }, [&] { return h2::impl::FUN_00427c10(g7_self, nullptr, (uint32_t)(uintptr_t)g7_vis); });
    }
}
