// Differential test: FUN_00426040 (0x00426040), __thiscall, one stack argument (the stream, RET 4).
// Mocks: the stream S: vf2 (+0x08, 1 arg), vf4 (+0x10, write(ptr, n): logs n and up to 64 bytes behind ptr, so stack cells compare by content), vf10 (+0x28, 1 arg);
// O = [this+8]: vf7 (+0x1C) returns the list L, vf8 (+0x20) returns the payload block P; L: vf5 (+0x14, MockU32), vf18 / vf20 (+0x48 / +0x50, 1 arg: write the whole 12-byte cursor,
// vf20 ends the loop a third of the time); the direct getter 0x00472240 (site 0x00426136, thiscall, no args) returns the record base B.
// The table [this+0xC] holds [O+0x10] + 1 entries (0..7, or [O+0x10] = -1 for none): 0, B + k*0x70, B + k*0x70 + odd offsets, values below B and random values; after the write
// it is converted back. All of S's write calls are compared by content.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00426040.cpp"

namespace {
alignas(16) uint8_t e40_self[0x40], e40_s[0x20], e40_o[0x40], e40_l[0x20], e40_p[0x80], e40_t[0x40];
lab::MockVT e40_svt, e40_ovt, e40_lvt;
uint32_t e40_base = 0;
uint32_t __fastcall e40_W(void* self, void*, const uint8_t* p, uint32_t n) {
    lab::rec(4u, self, n);
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(p[i]);
    return lab::ret32();
}
void* __fastcall e40_V7(void* self, void*) { lab::rec(7u, self); return e40_l; }
void* __fastcall e40_V8(void* self, void*) { lab::rec(8u, self); return e40_p; }
uint32_t __fastcall e40_V18(void* self, void*, uint32_t* p) {
    lab::rec(18u, self);
    p[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall e40_V20(void* self, void*, uint32_t* p) {
    lab::rec(20u, self, p[0], p[1], p[2]);
    p[0] = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall e40_M2240(void* self, void*) { lab::rec(0x00472240u, self); return e40_base; }
} // namespace

LAB_TEST(0x00426040, 422, FUN_00426040) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00426040;
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&e40_M2240);
    cm.sites({0x00426136});
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    e40_svt.set(2, (void*)&lab::MockU32<2u, uint32_t>::fn);
    e40_svt.set(4, (void*)&e40_W);
    e40_svt.set(10, (void*)&lab::MockU32<10u, uint32_t>::fn);
    e40_ovt.set(7, (void*)&e40_V7);
    e40_ovt.set(8, (void*)&e40_V8);
    e40_lvt.set(5, (void*)&lab::MockU32<5u>::fn);
    e40_lvt.set(18, (void*)&e40_V18);
    e40_lvt.set(20, (void*)&e40_V20);
    lab::Scene sc;
    sc.add(e40_self, sizeof e40_self);
    sc.add(e40_s, sizeof e40_s);
    sc.add(e40_o, sizeof e40_o);
    sc.add(e40_l, sizeof e40_l);
    sc.add(e40_p, sizeof e40_p);
    sc.add(e40_t, sizeof e40_t);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, e40_self, sizeof e40_self);
        lab::fill(c.rng, e40_s, sizeof e40_s);
        lab::fill(c.rng, e40_o, sizeof e40_o);
        lab::fill(c.rng, e40_l, sizeof e40_l);
        lab::fill(c.rng, e40_p, sizeof e40_p);
        lab::fill(c.rng, e40_t, sizeof e40_t);
        lab::putp(e40_s, 0, e40_svt.slot);
        lab::putp(e40_o, 0, e40_ovt.slot);
        lab::putp(e40_l, 0, e40_lvt.slot);
        lab::putp(e40_self, 8, e40_o);
        lab::putp(e40_self, 0xC, e40_t);
        e40_base = c.rng.u32();
        const uint32_t last = c.rng.below(9) - 1;              // -1 .. 7
        lab::put32(e40_o, 0x10, last);
        for (uint32_t k = 0; k < 8; ++k) {
            const uint32_t m = c.rng.below(6);
            const uint32_t v = m == 0 ? 0u : m == 1 ? 0xFFFFFFFFu : m == 2 ? e40_base + c.rng.below(0x200) * 0x70 : m == 3 ? e40_base + c.rng.below(0x2000)
                             : m == 4 ? e40_base - c.rng.below(0x2000) : c.rng.u32();
            lab::put32(e40_t, k * 4, v);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e40_self, e40_s); }, [&] { return h2::impl::FUN_00426040(e40_self, nullptr, (uint32_t)(uintptr_t)e40_s); });
    }
}
