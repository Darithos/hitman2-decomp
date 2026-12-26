// Differential test: ZGROUP_vf156 (0x0043FF30, RET 12: add a child to a group) against the original code. Lab v2 + the g_pSysInterface fixture (sysif.h).
//   Objects: this (vtable: slots 147 (RET 4), 154 (RET 0)), the geometry object [this+8] (+0x3C flags), the child O (+0x3C flags, +0x50, +0x54 payload, +0x60, +0x64), payloads with class
//   blocks (+0x23 flags: 0x100000 group / 0x800000 / 0x20001C / 0x200002 / random), list elements for this+0x54 and the 0x005BB070 walk, the old parent (slot 157, RET 8), the receivers of
//   slots 183 / 181 (RET 4), the engine object (sys+0x98: +4 = X with slot 14 (RET 12, NAKED pass-through: logs its entry EAX = X's vtable; returns it or a random value), +0xBAB byte).
//   Direct callees (callmock.h, all logged with ECX and their arguments): 0x005BDA20 (returns the old parent), 0x005BB160, 0x005BF820 (__fastcall ECX/EDX: returns 2 half of the time, else 0/1/3),
//   0x005BDA10, 0x005BB070 (deterministic per object: returns the test's 'next' field at +0x6C, an element or NULL), 0x005BB0A0, 0x005BC210, 0x00404C80, 0x00424300 (random reference), 0x005BDA60 / 0x005BDAC0 (a receiver or NULL), 0x00440270,
//   0x005BF250 (random), 0x005BB3F0; 0x005BE010 / 0x005BE4D0 / 0x005BAA80 are NAKED pass-throughs that log their entry EAX and return it half of the time (the EAX chain reaching the
//   caller), else a random value. Branch fields are set to the tested bits / zero / the compared constants explicitly. Compared: full EAX, the log, every block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf156.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_geo[0x60];
alignas(16) uint8_t g_O[0x80];
alignas(16) uint8_t g_pay[3][0x40];
alignas(16) uint8_t g_cls[4][0x40];
alignas(16) uint8_t g_el[3][0x70];
alignas(16) uint8_t g_parent[0x20];
alignas(16) uint8_t g_recv[2][0x20];
alignas(16) uint8_t g_X[0x20];
lab::MockVT g_vtSelf, g_vtParent, g_vtRecv, g_vtX;


uint32_t __fastcall M5BDA20(void* o, void*) { lab::rec(0x005BDA20u, o); return (uint32_t)(uintptr_t)g_parent; }
uint32_t __fastcall M5BB160(void* o, void*) { lab::rec(0x005BB160u, o); return lab::ret32(); }
uint32_t __fastcall M5BF820(uint32_t ecx, uint32_t edx) {
    lab::rec(0x005BF820u, nullptr, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 2u : (r >> 1) % 4 == 2 ? 3u : (r >> 1) % 2;
}
uint32_t __fastcall M5BDA10(void* o, void*, uint32_t a) { lab::rec(0x005BDA10u, o, a); return lab::ret32(); }
uint32_t __fastcall M5BB070(void* o, void*) { lab::rec(0x005BB070u, o); return lab::get32(o, 0x6C); }     // deterministic per object like the real one (the test's 'next' at +0x6C)
uint32_t __fastcall M5BB0A0(void* o, void*, uint32_t a) { lab::rec(0x005BB0A0u, o, a); return lab::ret32(); }
uint32_t __fastcall M5BC210(void* o, void*, uint32_t a) { lab::rec(0x005BC210u, o, a); return lab::ret32(); }
uint32_t __fastcall M404C80(void* o, void*) { lab::rec(0x00404C80u, o); return lab::ret32(); }
uint32_t __fastcall M424300(void* e, void*, uint32_t a) { lab::rec(0x00424300u, e, a); return lab::ret32(); }
uint32_t __fastcall M5BDA60(void* g, void*) { lab::rec(0x005BDA60u, g); return (lab::ret32() & 1) ? (uint32_t)(uintptr_t)g_recv[0] : 0u; }
uint32_t __fastcall M5BDAC0(void* g, void*) { lab::rec(0x005BDAC0u, g); return (lab::ret32() & 1) ? (uint32_t)(uintptr_t)g_recv[1] : 0u; }
uint32_t __fastcall M440270(void* s, void*) { lab::rec(0x00440270u, s); return lab::ret32(); }
uint32_t __fastcall M5BF250(void* g, void*) { lab::rec(0x005BF250u, g); return lab::ret32(); }
uint32_t __fastcall M5BB3F0(void* o, void*, uint32_t a) { lab::rec(0x005BB3F0u, o, a); return lab::ret32(); }
uint32_t __cdecl HPass(uint32_t tag, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(tag, ecxv, eaxIn, a1);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5BE010() { __asm { push 0
                                           push eax
                                           push ecx
                                           push 0x005BE010
                                           call HPass
                                           add  esp, 16
                                           ret } }
__declspec(naked) void M5BE4D0() { __asm { push 0
                                           push eax
                                           push ecx
                                           push 0x005BE4D0
                                           call HPass
                                           add  esp, 16
                                           ret } }
__declspec(naked) void M5BAA80() { __asm { push dword ptr [esp + 4]
                                           push eax
                                           push ecx
                                           push 0x005BAA80
                                           call HPass
                                           add  esp, 16
                                           ret  4 } }
uint32_t __cdecl H14(void* x, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(14, x, eaxIn, a, b, c3);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M14() {           // RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H14
        add  esp, 20
        ret  12
    }
}
uint32_t pickFlags(lab::Rng& r) {
    switch (r.below(6)) {
    case 0: return 0x100000u | (r.u32() & 0x00EFFFFFu & ~0x800000u);
    case 1: return 0x800000u | (r.u32() & 0x007FFFFFu & ~0x100000u);
    case 2: return 0x20001Cu;
    case 3: return 0x200002u;
    case 4: return 0x100000u | 0x800000u;
    default: return r.u32();
    }
}
} // namespace

LAB_TEST(0x0043FF30, 788, ZGROUP_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043FF30;
    lab::CallMocks cm;
    cm.mock(0x005BDA20, (void*)&M5BDA20);
    cm.mock(0x005BB160, (void*)&M5BB160);
    cm.mock(0x005BF820, (void*)&M5BF820);
    cm.mock(0x005BDA10, (void*)&M5BDA10);
    cm.mock(0x005BB070, (void*)&M5BB070);
    cm.mock(0x005BB0A0, (void*)&M5BB0A0);
    cm.mock(0x005BC210, (void*)&M5BC210);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.mock(0x00424300, (void*)&M424300);
    cm.mock(0x005BDA60, (void*)&M5BDA60);
    cm.mock(0x005BDAC0, (void*)&M5BDAC0);
    cm.mock(0x00440270, (void*)&M440270);
    cm.mock(0x005BF250, (void*)&M5BF250);
    cm.mock(0x005BB3F0, (void*)&M5BB3F0);
    cm.mock(0x005BE010, (void*)&M5BE010);
    cm.mock(0x005BE4D0, (void*)&M5BE4D0);
    cm.mock(0x005BAA80, (void*)&M5BAA80);
    cm.sites({0x0043FF3C, 0x0043FF4C, 0x0043FF7C, 0x0043FF98, 0x0043FFC5, 0x00440020, 0x0044002F, 0x00440037, 0x00440041, 0x0044004C, 0x00440057, 0x00440064, 0x0044007C,
              0x00440089, 0x004400AE, 0x004400E1, 0x0044010B, 0x00440131, 0x00440142, 0x00440159, 0x004401EB, 0x00440204, 0x0044020C, 0x00440228, 0x0044022F, 0x00440238});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtSelf.set(147, (void*)&lab::MockU32<147, uint32_t>::fn);
    g_vtSelf.set(154, (void*)&lab::MockU32<154>::fn);
    g_vtParent.set(157, (void*)&lab::MockU32<157, uint32_t, uint32_t>::fn);
    g_vtRecv.set(183, (void*)&lab::MockU32<183, uint32_t>::fn);
    g_vtRecv.set(181, (void*)&lab::MockU32<181, uint32_t>::fn);
    g_vtX.set(14, (void*)&M14);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_geo, sizeof g_geo);
    sc.add(g_O, sizeof g_O);
    for (auto& p : g_pay) sc.add(p, sizeof p);
    for (auto& k : g_cls) sc.add(k, sizeof k);
    for (auto& e : g_el) sc.add(e, sizeof e);
    sc.add(g_parent, sizeof g_parent);
    for (auto& r : g_recv) sc.add(r, sizeof r);
    sc.add(g_X, sizeof g_X);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_geo, sizeof g_geo);
        lab::fill(c.rng, g_O, sizeof g_O);
        for (auto& p : g_pay) lab::fill(c.rng, p, sizeof p);
        for (auto& k : g_cls) lab::fill(c.rng, k, sizeof k);
        for (auto& e : g_el) lab::fill(c.rng, e, sizeof e);
        lab::fill(c.rng, g_parent, sizeof g_parent);
        for (auto& r : g_recv) lab::fill(c.rng, r, sizeof r);
        lab::fill(c.rng, g_X, sizeof g_X);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_parent, 0, g_vtParent.slot);
        for (auto& r : g_recv) lab::putp(r, 0, g_vtRecv.slot);
        lab::putp(g_X, 0, g_vtX.slot);
        lab::putp(sys.engine, 4, g_X);
        if (c.rng.coin()) sys.engine[0xBAB] = 0;
        lab::putp(g_self, 8, g_geo);
        for (int k = 0; k < 4; ++k) lab::put32(g_cls[k], 0x23, pickFlags(c.rng));
        for (int k = 0; k < 3; ++k) {
            lab::putp(g_pay[k], 0xC, g_cls[c.rng.below(4)]);
            if (c.rng.coin()) lab::put32(g_pay[k], 0x30, lab::get32(g_pay[k], 0x30) & ~0x18000u);
        }
        auto pay = [&]() -> void* { return c.rng.below(4) == 0 ? nullptr : (void*)g_pay[c.rng.below(3)]; };
        for (auto& e : g_el) lab::putp(e, 0x54, pay());
        for (int k = 0; k < 3; ++k) {                                   // 0x005BB070 'next' (+0x6C, a field the function does not use): a forward element or NULL (no cycles)
            const uint32_t j = k + 1 + c.rng.below(3);
            lab::putp(g_el[k], 0x6C, j < 3 && c.rng.below(4) != 0 ? (void*)g_el[j] : nullptr);
        }
        lab::putp(g_O, 0x6C, c.rng.coin() ? nullptr : (void*)g_el[c.rng.below(3)]);
        lab::putp(g_O, 0x54, pay());
        if (c.rng.coin()) lab::put32(g_O, 0x50, 0);
        if (c.rng.coin()) lab::put32(g_O, 0x64, 0);
        // flags words: the tested bits forced on / off at random
        uint32_t f = lab::get32(g_O, 0x3C);
        if (c.rng.coin()) f &= ~0x200C00u;
        if (c.rng.coin()) f &= ~0x40000u; else f |= 0x40000u;
        if (c.rng.coin()) f &= ~0x400u;
        lab::put32(g_O, 0x3C, f);
        uint32_t g = lab::get32(g_geo, 0x3C);
        if (c.rng.coin()) g &= ~0x40040000u;
        else if (c.rng.coin()) g = (g & ~0x40040000u) | 0x40000000u;
        if (c.rng.coin()) g &= ~0x800u;
        if (c.rng.coin()) g |= 0x400u;
        lab::put32(g_geo, 0x3C, g);
        const uint32_t t = c.rng.below(4);
        lab::putp(g_self, 0x54, t == 3 ? nullptr : (void*)g_el[t]);
        if (c.rng.coin()) lab::put32(g_self, 0x50, 0);
        const uint32_t a2 = c.rng.coin() ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32() | 1u;
        const uint32_t a3 = c.rng.coin() ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_O, a2, a3); }, [&] { return h2::impl::ZGROUP_vf156(g_self, nullptr, g_O, a2, a3); });
    }
}
