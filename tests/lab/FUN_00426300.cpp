// Differential test: FUN_00426300 (0x00426300), __thiscall, one stack argument (the save context, RET 4).
// Direct mocks: 0x004264C0 (sites 0x00426328 / 0x00426406, thiscall RET 8: this, ctx, x) logs and sometimes rewrites the bitmap bytes (the original re-reads them after the call);
// 0x00472240 (sites 0x00426330 / 0x0042636E, thiscall getter) returns the record array base.
// The stream St = [ctx]: vf2 (+0x08, 1 arg, MockU32); vf4 (+0x10, write(p, n)): NAKED, logs n and up to 16 bytes behind p (stack cells compare by content), returns its entry EAX
// (not logged: at most sites it is a stack address) a third of the time, else a random EAX -- so the last call's preloaded EAX (St's vtable) is checked through the return value.
// Fixtures: g_pSysInterface -> S, [S+0x98] -> E, [E+0xAD8] -> Q (Q+8 is the value handed to 0x004264C0); ctx = [St][?][bitmap][count 0..3]; 24 records of 0x70 bytes (flag 0x4000000 at
// +0x3C random, parent chain +0x50 through two nodes).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00426300.cpp"

namespace {
alignas(16) uint8_t gb_self[0x20], gb_o14[0x20], gb_ctx[0x10], gb_st[0x10], gb_bits[8], gb_recs[24 * 0x70], gb_n1[0x60], gb_n2[0x60], gb_sys[0x100], gb_e[0xB00], gb_q[0x10];
lab::MockVT gb_stvt;
uint32_t gb_count = 0;
uint32_t __fastcall gb_M64C0(void* self, void*, void* ctx, uint32_t x) {
    lab::rec(0x004264C0u, self, ctx, x, gb_bits[0], gb_bits[1], gb_bits[2]);
    if ((lab::ret32() & 3) == 0)
        for (uint32_t i = 0; i < gb_count && i < 3; ++i) gb_bits[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall gb_M2240(void* self, void*) { lab::rec(0x00472240u, self); return (uint32_t)(uintptr_t)gb_recs; }
uint32_t __cdecl gb_H4(void* self, uint32_t eaxIn, const uint8_t* p, uint32_t n) {
    lab::rec(4u, self, n);
    for (uint32_t i = 0; i < n && i < 16; ++i) lab::g_env.log.push_back(p[i]);
    return (lab::ret32() % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void gb_V4() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        call gb_H4
                                        add  esp, 16
                                        ret  8 } }
} // namespace

LAB_TEST(0x00426300, 445, FUN_00426300) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00426300;
    lab::CallMocks cm;
    cm.mock(0x004264C0, (void*)&gb_M64C0);
    cm.mock(0x00472240, (void*)&gb_M2240);
    cm.sites({0x00426328, 0x00426406, 0x00426330, 0x0042636E});
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    gb_stvt.set(2, (void*)&lab::MockU32<2u, uint32_t>::fn);
    gb_stvt.set(4, (void*)&gb_V4);
    lab::Scene sc;
    sc.add(gb_self, sizeof gb_self);
    sc.add(gb_o14, sizeof gb_o14);
    sc.add(gb_ctx, sizeof gb_ctx);
    sc.add(gb_st, sizeof gb_st);
    sc.add(gb_bits, sizeof gb_bits);
    sc.add(gb_recs, sizeof gb_recs);
    sc.add(gb_n1, sizeof gb_n1);
    sc.add(gb_n2, sizeof gb_n2);
    sc.add(gb_e, sizeof gb_e);
    sc.add(gb_q, sizeof gb_q);
    sc.globalPtr(0x006A8C64, gb_sys, sizeof gb_sys);
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, gb_self, sizeof gb_self);
        lab::fill(c.rng, gb_o14, sizeof gb_o14);
        lab::fill(c.rng, gb_ctx, sizeof gb_ctx);
        lab::fill(c.rng, gb_st, sizeof gb_st);
        lab::fill(c.rng, gb_bits, sizeof gb_bits);
        lab::fill(c.rng, gb_recs, sizeof gb_recs);
        lab::fill(c.rng, gb_n1, sizeof gb_n1);
        lab::fill(c.rng, gb_n2, sizeof gb_n2);
        lab::fill(c.rng, gb_sys, sizeof gb_sys);
        lab::fill(c.rng, gb_e, sizeof gb_e);
        lab::fill(c.rng, gb_q, sizeof gb_q);
        lab::putp(gb_self, 0x14, gb_o14);
        lab::putp(gb_sys, 0x98, gb_e);
        lab::putp(gb_e, 0xAD8, gb_q);
        sc.globalPtr(0x006A8C64, gb_sys, 0);
        lab::putp(gb_st, 0, gb_stvt.slot);
        lab::putp(gb_ctx, 0, gb_st);
        lab::putp(gb_ctx, 8, gb_bits);
        gb_count = c.rng.below(4);
        lab::put32(gb_ctx, 0xC, gb_count);
        for (int k = 0; k < 3; ++k) { const uint32_t m = c.rng.below(4); gb_bits[k] = m == 0 ? 0 : m == 1 ? 0xFF : (uint8_t)c.rng.u32(); }
        lab::putp(gb_n1, 0x50, c.rng.coin() ? nullptr : gb_n2);
        lab::putp(gb_n2, 0x50, nullptr);
        for (uint32_t k = 0; k < 24; ++k) {
            uint8_t* r = gb_recs + k * 0x70;
            lab::put32(r, 0x3C, c.rng.coin() ? (c.rng.u32() | 0x4000000u) : (c.rng.u32() & ~0x4000000u));
            const uint32_t pk = c.rng.below(4);
            lab::putp(r, 0x50, pk == 0 ? (void*)gb_n1 : pk == 1 ? (void*)gb_n2 : nullptr);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(gb_self, gb_ctx); }, [&] { return h2::impl::FUN_00426300(gb_self, nullptr, (uint32_t)(uintptr_t)gb_ctx); });
    }
}
