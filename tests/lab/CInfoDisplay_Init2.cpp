// Differential test: CInfoDisplay_Init2 (0x0053D7F0) against the original code. __thiscall, no stack argument, plain RET.
// self (vf033 -> W), W (vf203 -> GFX), GFX (vf144 2 args, vf175 2 args, vf176 3 args; the creators return one of four object blocks O0..O3 at random, so
// aliasing between the four row pointers exercises the order of the +0x98 stores), O blocks (vf148 1 arg, vf139 1 arg). GeomRefToPtr 0x00424330 mocked
// (__thiscall RET 4); InitLocations 0x0053D970 mocked by a NAKED pass-through (returns its entry EAX unchanged / AL replaced / random) so the EAX preload is
// checked. g_pSysInterface through lab::SysIf ([sys+0x64] random per case).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CInfoDisplay_Init2.cpp"

namespace {
alignas(16) uint8_t ci2_self[0x180];
alignas(16) uint8_t ci2_W[0x20];
alignas(16) uint8_t ci2_G[0x20];
alignas(16) uint8_t ci2_O[4][0xA0];

void* __fastcall ci2_vf033(void* s, void*) { lab::rec(0xA0000033, s); return ci2_W; }
void* __fastcall ci2_vf203(void* s, void*) { lab::rec(0xA0000203, s); return ci2_G; }
void* ci2_pick() { return ci2_O[lab::ret32() % 4]; }
void* __fastcall ci2_vf144(void* s, void*, uint32_t a, uint32_t b) { lab::rec(0xA0000144, s, a, b); return (void*)(uintptr_t)lab::ret32(); }
void* __fastcall ci2_vf175(void* s, void*, uint32_t a, uint32_t b) { lab::rec(0xA0000175, s, a, b); return ci2_pick(); }
void* __fastcall ci2_vf176(void* s, void*, uint32_t a, uint32_t b, uint32_t d) { lab::rec(0xA0000176, s, a, b, d); return ci2_pick(); }
uint32_t __cdecl ci2_H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x0053D970, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ci2_InitLoc() { __asm { push ecx
                                               push eax
                                               call ci2_H
                                               add  esp, 8
                                               ret } }
} // namespace

LAB_TEST(0x0053D7F0, 370, CInfoDisplay_Init2) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x0053D7F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x0053D970, (void*)&ci2_InitLoc);
    cm.sites({0x0053D820, 0x0053D94B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vs, vw, vg, vo;
    vs.set(33, (void*)&ci2_vf033);
    vw.set(203, (void*)&ci2_vf203);
    vg.set(144, (void*)&ci2_vf144);
    vg.set(175, (void*)&ci2_vf175);
    vg.set(176, (void*)&ci2_vf176);
    vo.set(148, (void*)&lab::MockU32<0xA0000148, uint32_t>::fn);
    vo.set(139, (void*)&lab::MockU32<0xA0000139, uint32_t>::fn);

    lab::SysIf sys;
    lab::Scene sc;
    sc.add(ci2_self, sizeof ci2_self);
    sc.add(ci2_W, sizeof ci2_W);
    sc.add(ci2_G, sizeof ci2_G);
    sc.add(ci2_O, sizeof ci2_O);
    sys.declare(sc);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, ci2_self, sizeof ci2_self);
        lab::fill(c.rng, ci2_W, sizeof ci2_W);
        lab::fill(c.rng, ci2_G, sizeof ci2_G);
        lab::fill(c.rng, ci2_O, sizeof ci2_O);
        sys.fill(c.rng);
        lab::putp(ci2_self, 0, vs.slot);
        lab::putp(ci2_W, 0, vw.slot);
        lab::putp(ci2_G, 0, vg.slot);
        for (int k = 0; k < 4; ++k) lab::putp(ci2_O[k], 0, vo.slot);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(ci2_self); },
                  [&] { return h2::impl::CInfoDisplay_Init2(ci2_self, nullptr); });
    }
}
