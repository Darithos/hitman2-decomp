// Differential test: ZGEOM_vf109 (0x0043CC50) against the original code. Globals: g_pSysInterface (0x006A8C64) is driven between TWO sysif fixtures (A and B): the original re-reads the
// global and [g+0x98] before every engine-object call; the mocks of the objects rewrite the global, [A+0x98] / [B+0x98], this+8, the flag bit 0x800000 of the child objects and their +0x54 pointers,
// so every re-read of the original is checked in position (ECX of each mocked call = the engine object, logged).
// Mocked direct callees: 0x424300 / 0x424310 / 0x424330 (IDs / zero tests), 0x424320 (ID -> one of three child blocks or 0; never garbage: it is dereferenced, and its last call's full EAX
// (r & ~0xFF | r != 0) is the function's EAX), 0x5BDB80 (4 args), 0x5BBFA0 (2 args), the list object 0x5AE590 (writes the whole 0xAC-byte room), 0x5ADEC0, 0x5AE270, 0x5AE2D0 (the iterator: writes
// the 3-dword buffer, it[0] zero / non-zero, returns the next ID) and 0x5AE5C0. Virtual slots on `this` (21 writes the stack dword X, 82, 67 with four args, 83) and on the child +0x54 objects (82, 83).
// Stack buffers (X, it, L) are never logged by address. Path A (flag bit 0x100000 set) and path B (clear) are both driven, every early `xor al,al` exit, X == 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf109.cpp"

namespace {
alignas(16) uint8_t g_self[0x80], g_E8[2][0x80], g_F[0x80], g_obj[3][0x80], g_O54[3][0x80];
lab::MockVT g_vtT, g_vtO;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
lab::Scene* g_sc = nullptr;
int g_c21 = 0, g_c2d0 = 0;

uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
void Perturb() {
    const uint32_t k = lab::ret32();
    if (k & 0x01) g_sc->setG<uint32_t>(0x006A8C64, B((k & 0x02) ? g_sysB->blk : g_sysA->blk));
    if (k & 0x04) { lab::putp(g_sysA->blk, 0x98, (k & 0x08) ? g_sysB->engine : g_sysA->engine); lab::putp(g_sysB->blk, 0x98, (k & 0x10) ? g_sysA->engine : g_sysB->engine); }
    if (k & 0x20) lab::putp(g_self, 8, g_E8[(k >> 6) & 1]);
    if (k & 0x80) { uint8_t* o = g_obj[(k >> 8) % 3]; lab::put32(o, 0x3C, lab::get32(o, 0x3C) ^ 0x00800000u); }
    if (k & 0x400) lab::putp(g_obj[(k >> 11) % 3], 0x54, (k & 0x2000) ? nullptr : g_O54[(k >> 14) % 3]);
    if (k & 0x10000) { uint8_t* e = g_E8[(k >> 17) & 1]; lab::put32(e, 0x3C, lab::get32(e, 0x3C) ^ 0x00800000u); }
}
template <unsigned S, class... A> struct MP {
    static uint32_t __fastcall fn(void* self, void*, A... a) { lab::rec(S, self, a...); const uint32_t r = lab::ret32(); Perturb(); return r; }
};
uint32_t __fastcall M424320(void* eo, void*, uint32_t id) {
    lab::rec(0x00424320, eo, id);
    const uint32_t r = lab::ret32();
    Perturb();
    return (r & 3) == 0 ? 0u : B(g_obj[(r >> 4) % 3]);
}
uint32_t __fastcall M424330(void* eo, void*, uint32_t id) {
    lab::rec(0x00424330, eo, id);
    const uint32_t r = lab::ret32();
    Perturb();
    return (r & 3) == 0 ? 0u : (lab::ret32() | 1u);
}
void __fastcall M5AE590(void* L, void*) {
    lab::rec(0x005AE590, nullptr);
    memset(L, 0xA7, 0xAC);                                      // the whole 0xAC-byte room of the local list
    for (int i = 0; i < 7; ++i) lab::put32(L, i * 4, lab::ret32());
}
uint32_t __fastcall M5ADEC0(void* L, void*, uint32_t id) {
    lab::rec(0x005ADEC0, nullptr, id);
    Perturb();
    return lab::ret32();
}
uint32_t __fastcall M5AE270(void* L, void*, uint32_t* it) {
    lab::rec(0x005AE270, nullptr);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* L, void*, uint32_t* it) {
    lab::rec(0x005AE2D0, nullptr);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    const uint32_t r = lab::ret32();
    if (++g_c2d0 > 5 || (r & 3) == 0) it[0] = 0; else it[0] |= 1;
    Perturb();
    return lab::ret32();
}
uint32_t __fastcall M5AE5C0(void* L, void*) {
    lab::rec(0x005AE5C0, nullptr);
    return lab::ret32();
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* x) {
    lab::rec(21, self);
    const uint32_t r = lab::ret32();
    *x = (++g_c21 > 4 || (r & 3) == 0) ? 0u : (lab::ret32() | 1u);
    Perturb();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043CC50, 741, ZGEOM_vf109) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043CC50;
    lab::SysIf sysA, sysB;
    g_sysA = &sysA; g_sysB = &sysB;
    g_vtT.set(21, (void*)&Slot21);
    g_vtT.set(82, (void*)&MP<82>::fn);
    g_vtT.set(67, (void*)&MP<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    g_vtT.set(83, (void*)&MP<83>::fn);
    g_vtO.set(82, (void*)&MP<1082>::fn);
    g_vtO.set(83, (void*)&MP<1083>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&MP<0x00424310, uint32_t>::fn);
    cm.mock(0x00424300, (void*)&MP<0x00424300, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005ADEC0, (void*)&M5ADEC0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.mock(0x005BDB80, (void*)&MP<0x005BDB80, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&MP<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043CC7B, 0x0043CC96, 0x0043CCBE, 0x0043CCC8, 0x0043CCEA, 0x0043CCF8, 0x0043CD1D, 0x0043CD54, 0x0043CD6D, 0x0043CD7F, 0x0043CD94, 0x0043CDA6, 0x0043CDC3, 0x0043CDE7,
              0x0043CDF5, 0x0043CE17, 0x0043CE44, 0x0043CE84, 0x0043CEC4, 0x0043CEF9, 0x0043CF14});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    g_sc = &sc;
    sc.add(g_self, sizeof g_self);
    for (auto& e : g_E8) sc.add(e, sizeof e);
    sc.add(g_F, sizeof g_F);
    for (auto& o : g_obj) sc.add(o, sizeof o);
    for (auto& o : g_O54) sc.add(o, sizeof o);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    sysA.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (auto& e : g_E8) lab::fill(c.rng, e, sizeof e);
        lab::fill(c.rng, g_F, sizeof g_F);
        for (auto& o : g_obj) lab::fill(c.rng, o, sizeof o);
        for (auto& o : g_O54) lab::fill(c.rng, o, sizeof o);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, B(sysA.blk));
        lab::putp(g_self, 0, g_vtT.slot);
        for (auto& o : g_O54) lab::putp(o, 0, g_vtO.slot);
        const bool pathA = c.rng.coin();
        lab::put32(g_F, 0x23, pathA ? (lab::get32(g_F, 0x23) | 0x00100000u) : (lab::get32(g_F, 0x23) & ~0x00100000u));
        lab::putp(g_self, 0xC, g_F);
        if (pathA) {
            const uint32_t m = c.rng.below(5);
            if (m == 0) lab::put32(g_self, 8, 0); else if (m == 1) lab::putp(g_self, 8, g_E8[0]); else lab::put32(g_self, 8, c.rng.u32() | 1u);
        } else {
            lab::putp(g_self, 8, g_E8[c.rng.below(2)]);
        }
        for (auto& o : g_obj) { lab::putp(o, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)g_O54[c.rng.below(3)]); if (c.rng.below(2)) lab::put32(o, 0x3C, lab::get32(o, 0x3C) & ~0x00800000u); }
        for (auto& e : g_E8) if (c.rng.below(2)) lab::put32(e, 0x3C, lab::get32(e, 0x3C) & ~0x00800000u);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_c21 = g_c2d0 = 0; return original(g_self); },
                  [&] { g_c21 = g_c2d0 = 0; return h2::impl::ZGEOM_vf109(g_self, nullptr); });
    }
}
