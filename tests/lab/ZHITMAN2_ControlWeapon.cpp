// Differential test: ZHITMAN2_ControlWeapon (0x0051C7A0, __thiscall, no stack argument, plain RET) against the original code. EAX compared in full.
// this has a MockVT with slots 309 / 310 (0 args), 239 (1 arg), 291 (5 args); the items (item, other) share one with 177 / 203 / 206 / 170 (0 args),
// 115 (1 arg), 171 (2 args); the weapon templates (wt, ot) one with 193 / 194 (0 args). Every mock and the direct mocks 0x0051C360 (RET 8),
// 0x0051CD00 (RET 16), 0x0051E7E0 / 0x0051D6D0 / 0x0051D880 / 0x0051DCC0 (RET 4), 0x0051CBE0 / 0x0046FE10 (RET 0) are naked pass-throughs: they log
// ECX and every argument dword they pop, and return either their entry EAX with a scripted AL (bool slots) or a scripted full value, so the
// AL-only exits and the preloaded EAX of every call are compared. Scripted results: 309 -> item / other / 0, 310 -> other / item / 0,
// 177 -> one of two kinds (equal / not), 203 -> wt on its first call (the original dereferences it unchecked), then ot / wt / 0, 170 -> 3 / other.
// Driven: [this+0x1182] > 0 / <= 0, the byte [[g_pSysInterface+0x98]+0xB98], [this+0x11B3] == item / not, the bytes [this+0x1170] / [this+0x1175],
// [this+0xD7A] 0 / not and +0x800 / +0xC00 against [g_pSysInterface+0x38] at the boundaries, [this+0x11F0] == 1 / not.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHITMAN2_ControlWeapon.cpp"

namespace {
alignas(16) uint8_t Tcw_this[0x1200], Tcw_item[0x20], Tcw_other[0x20], Tcw_wt[0x20], Tcw_ot[0x20], Tcw_sys[0x100], Tcw_eng[0xC00];
uint32_t Tcw_n203, Tcw_bias;
uint32_t Tcw_P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void Tcw_Reset() { Tcw_n203 = 0; }

uint32_t Tcw_Bool(uint32_t inEax, uint32_t zeroIn4) {
    const uint32_t al = (lab::ret32() % 4u) < zeroIn4 ? 0u : ((lab::ret32() | 1u) & 0xFFu);
    const uint32_t base = (lab::ret32() & 1) ? inEax : lab::ret32();
    return (base & 0xFFFFFF00u) | al;
}
uint32_t Tcw_Full(uint32_t inEax) { return (lab::ret32() & 1) ? inEax : lab::ret32(); }

uint32_t __cdecl Tcw_H(uint32_t id, void* self, uint32_t n, const uint32_t* args, uint32_t inEax) {
    lab::rec(id, self);
    for (uint32_t i = 0; i < n; ++i) lab::g_env.log.push_back(args[i]);
    lab::g_env.log.push_back(inEax);   // the entry EAX too: every preload of the reimplementation is compared, not only those that reach the exit
    const uint32_t k = lab::ret32();
    switch (id) {
    case 309: { static const void* const r[] = {Tcw_item, Tcw_item, Tcw_item, Tcw_other, nullptr}; return Tcw_P(r[k % 5]); }
    case 310: { static const void* const r[] = {Tcw_other, Tcw_other, Tcw_item, nullptr}; return Tcw_P(r[k % 4]); }
    case 177: return (k % 3 == 0) ? inEax : ((k & 8) ? 0x1000u : 0x2000u);
    case 203: {
        if (Tcw_n203++ == 0) return Tcw_P(Tcw_wt);
        static const void* const r[] = {Tcw_ot, Tcw_ot, Tcw_wt, nullptr};
        return Tcw_P(r[k % 4]);
    }
    case 170: return (k % 3 == 0) ? 3u : Tcw_Full(inEax);
    case 115: case 193: case 194: return Tcw_Bool(inEax, Tcw_bias);
    case 239: case 0x0046FE10: return Tcw_Bool(inEax, 2);
    case 0x0051CD00: return Tcw_Bool(inEax, 3);
    default: return Tcw_Full(inEax);
    }
}
#define TCW_PASS(NAME, ID, N) __declspec(naked) void NAME() { __asm { push eax } __asm { lea edx, [esp + 8] } __asm { push edx } __asm { push N } \
    __asm { push ecx } __asm { push ID } __asm { call Tcw_H } __asm { add esp, 20 } __asm { ret 4 * N } }
TCW_PASS(Tcw_V309, 309, 0)
TCW_PASS(Tcw_V310, 310, 0)
TCW_PASS(Tcw_V239, 239, 1)
TCW_PASS(Tcw_V291, 291, 5)
TCW_PASS(Tcw_V177, 177, 0)
TCW_PASS(Tcw_V203, 203, 0)
TCW_PASS(Tcw_V206, 206, 0)
TCW_PASS(Tcw_V170, 170, 0)
TCW_PASS(Tcw_V115, 115, 1)
TCW_PASS(Tcw_V171, 171, 2)
TCW_PASS(Tcw_V193, 193, 0)
TCW_PASS(Tcw_V194, 194, 0)
TCW_PASS(Tcw_M360, 0x0051C360, 2)
TCW_PASS(Tcw_MD00, 0x0051CD00, 4)
TCW_PASS(Tcw_M7E0, 0x0051E7E0, 1)
TCW_PASS(Tcw_M6D0, 0x0051D6D0, 1)
TCW_PASS(Tcw_M880, 0x0051D880, 1)
TCW_PASS(Tcw_MCC0, 0x0051DCC0, 1)
TCW_PASS(Tcw_MBE0, 0x0051CBE0, 0)
TCW_PASS(Tcw_MFE10, 0x0046FE10, 0)
}

LAB_TEST(0x0051C7A0, 1077, ZHITMAN2_ControlWeapon) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051C7A0;
    lab::CallMocks cm;
    cm.mock(0x0051C360, (void*)&Tcw_M360);
    cm.mock(0x0051CD00, (void*)&Tcw_MD00);
    cm.mock(0x0051E7E0, (void*)&Tcw_M7E0);
    cm.mock(0x0051D6D0, (void*)&Tcw_M6D0);
    cm.mock(0x0051D880, (void*)&Tcw_M880);
    cm.mock(0x0051DCC0, (void*)&Tcw_MCC0);
    cm.mock(0x0051CBE0, (void*)&Tcw_MBE0);
    cm.mock(0x0046FE10, (void*)&Tcw_MFE10);
    cm.sites({0x0051C835, 0x0051C844, 0x0051C8AD, 0x0051C904, 0x0051C963, 0x0051C991, 0x0051CA56, 0x0051CA66, 0x0051CB17, 0x0051CB24,
              0x0051CB8B, 0x0051CBC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT tvt, ivt, wvt;
    tvt.set(309, (void*)&Tcw_V309);
    tvt.set(310, (void*)&Tcw_V310);
    tvt.set(239, (void*)&Tcw_V239);
    tvt.set(291, (void*)&Tcw_V291);
    ivt.set(177, (void*)&Tcw_V177);
    ivt.set(203, (void*)&Tcw_V203);
    ivt.set(206, (void*)&Tcw_V206);
    ivt.set(170, (void*)&Tcw_V170);
    ivt.set(115, (void*)&Tcw_V115);
    ivt.set(171, (void*)&Tcw_V171);
    wvt.set(193, (void*)&Tcw_V193);
    wvt.set(194, (void*)&Tcw_V194);
    lab::Scene sc;
    sc.add(Tcw_this, sizeof Tcw_this);
    sc.add(Tcw_item, sizeof Tcw_item);
    sc.add(Tcw_other, sizeof Tcw_other);
    sc.add(Tcw_wt, sizeof Tcw_wt);
    sc.add(Tcw_ot, sizeof Tcw_ot);
    sc.add(Tcw_sys, sizeof Tcw_sys);
    sc.add(Tcw_eng, sizeof Tcw_eng);
    sc.globalPtr(0x006A8C64, Tcw_sys, 0);
    for (int i = 0; i < 20000; ++i) {
        lab::fill(c.rng, Tcw_this, sizeof Tcw_this);
        lab::fill(c.rng, Tcw_item, sizeof Tcw_item);
        lab::fill(c.rng, Tcw_other, sizeof Tcw_other);
        lab::fill(c.rng, Tcw_wt, sizeof Tcw_wt);
        lab::fill(c.rng, Tcw_ot, sizeof Tcw_ot);
        lab::fill(c.rng, Tcw_sys, sizeof Tcw_sys);
        lab::fill(c.rng, Tcw_eng, sizeof Tcw_eng);
        sc.globalPtr(0x006A8C64, Tcw_sys, 0);
        lab::putp(Tcw_sys, 0x98, Tcw_eng);
        lab::putp(Tcw_this, 0, tvt.slot);
        lab::putp(Tcw_item, 0, ivt.slot);
        lab::putp(Tcw_other, 0, ivt.slot);
        lab::putp(Tcw_wt, 0, wvt.slot);
        lab::putp(Tcw_ot, 0, wvt.slot);
        if (c.rng.below(2)) lab::put32(Tcw_this, 0x1182, c.rng.below(3) ? 0u : (c.rng.u32() | 0x80000000u));
        if (c.rng.below(2)) Tcw_eng[0xB98] = 0;
        if (c.rng.below(2)) lab::putp(Tcw_this, 0x11B3, Tcw_item);
        if (c.rng.below(2)) Tcw_this[0x1170] = 0;
        if (c.rng.below(2)) Tcw_this[0x1175] = 0;
        if (c.rng.below(3)) lab::put32(Tcw_this, 0x11F0, c.rng.below(2) ? 1u : c.rng.below(3));
        Tcw_bias = c.rng.below(3);
        const uint32_t d7a = c.rng.below(2) ? 0u : c.rng.u32();
        lab::put32(Tcw_this, 0xD7A, d7a);
        static const int32_t deltas[] = {0x7FF, 0x800, 0x801, 0xBFF, 0xC00, 0xC01, 0, -1, 0x400, 0x1000};
        const uint32_t now = c.rng.below(5) ? d7a + (uint32_t)deltas[c.rng.below(10)] : c.rng.u32();
        lab::put32(Tcw_sys, 0x38, now);
        lab::Both(c, sc, c.rng.u32(), [&] { Tcw_Reset(); return original(Tcw_this); },
                  [&] { Tcw_Reset(); return h2::impl::ZHITMAN2_ControlWeapon(Tcw_this, nullptr); });
    }
}
