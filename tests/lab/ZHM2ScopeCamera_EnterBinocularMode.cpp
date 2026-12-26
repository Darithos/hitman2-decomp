// Differential test: ZHM2ScopeCamera_EnterBinocularMode (0x004F0D10) against the original code. __thiscall, no stack argument, plain RET; C++ reimplementation.
// Mocks: 0x004EFCC0 (site 0x004F0D22, thiscall plain RET); this->0x6E->vf136 (+0x220, one argument: logs the 16 bytes of the colour local); 0x00424330 (0x004F0D71, thiscall RET 4:
// returns the camera block or null); 0x004EBB10 (0x004F0D80), 0x004EB980 (0x004F0DAA, RET 4), 0x004EBB30 (0x004F0DB1) (thiscall); g->0x170C->vf31 (+0x7C, two arguments);
// cam->vf141 (+0x234, no argument); this->0x186->vf337 (+0x544, no argument: 0 or non-zero); g->0x189C->vf24 (+0x60, two arguments: scripted, sometimes 0); 0x00441300 (0x004F0E2A /
// 0x004F0E64, called with ECX = g->0x98->0xAD8 and one argument, RET 4: logs ECX; its result is the main path's EAX).
// Driven: cam null / not, vf337 zero / not, g->0x189C null / not (re-read: it may be null at the second test only through the fixture being null throughout), this->0x8A zero / not.
// Global g_pSysInterface (0x006A8C64): lab::SysIf. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2ScopeCamera_EnterBinocularMode.cpp"

namespace {
void* g_uhg_0d10_cam = nullptr;
uint32_t g_uhg_0d10_r = 0, g_uhg_0d10_v24zero = 0;
uint32_t __fastcall uhg_0d10_MFCC0(void* ecx, void*) { lab::rec(0x004EFCC0, ecx); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_V136(void* ecx, void*, const uint32_t* t) { lab::rec(136, ecx, t[0], t[1], t[2], t[3]); return lab::ret32(); }
void* __fastcall uhg_0d10_M4330(void* ecx, void*, uint32_t a) { lab::rec(0x00424330, ecx, a); return g_uhg_0d10_cam; }
uint32_t __fastcall uhg_0d10_MBB10(void* ecx, void*) { lab::rec(0x004EBB10, ecx); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_MB980(void* ecx, void*, uint32_t a) { lab::rec(0x004EB980, ecx, a); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_MBB30(void* ecx, void*) { lab::rec(0x004EBB30, ecx); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_V31(void* ecx, void*, uint32_t a, uint32_t b) { lab::rec(31, ecx, a, b); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_V141(void* ecx, void*) { lab::rec(141, ecx); return lab::ret32(); }
uint32_t __fastcall uhg_0d10_V337(void* ecx, void*) { lab::rec(337, ecx); return g_uhg_0d10_r; }
uint32_t __fastcall uhg_0d10_V24(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(24, ecx, a, b);
    const uint32_t v = lab::ret32();
    return (g_uhg_0d10_v24zero && b == 0x0068C4F0u) ? 0u : v;
}
uint32_t __fastcall uhg_0d10_M1300(void* ecx, void*, uint32_t a) { lab::rec(0x00441300, ecx, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004F0D10, 412, ZHM2ScopeCamera_EnterBinocularMode) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x004F0D10;
    lab::CallMocks cm;
    cm.mock(0x004EFCC0, (void*)&uhg_0d10_MFCC0);
    cm.mock(0x00424330, (void*)&uhg_0d10_M4330);
    cm.mock(0x004EBB10, (void*)&uhg_0d10_MBB10);
    cm.mock(0x004EB980, (void*)&uhg_0d10_MB980);
    cm.mock(0x004EBB30, (void*)&uhg_0d10_MBB30);
    cm.mock(0x00441300, (void*)&uhg_0d10_M1300);
    cm.sites({0x004F0D22, 0x004F0D71, 0x004F0D80, 0x004F0DAA, 0x004F0DB1, 0x004F0E2A, 0x004F0E64});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t o6e[0x20];
    alignas(16) uint8_t cam[0x20];
    alignas(16) uint8_t o170c[0x20];
    alignas(16) uint8_t o186[0x1170];
    alignas(16) uint8_t o189c[0x20];
    lab::MockVT v6e, vcam, v170c, v186, v189c;
    v6e.set(136, (void*)&uhg_0d10_V136);
    vcam.set(141, (void*)&uhg_0d10_V141);
    v170c.set(31, (void*)&uhg_0d10_V31);
    v186.set(337, (void*)&uhg_0d10_V337);
    v189c.set(24, (void*)&uhg_0d10_V24);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o6e, sizeof o6e);
    sc.add(cam, sizeof cam);
    sc.add(o170c, sizeof o170c);
    sc.add(o186, sizeof o186);
    sc.add(o189c, sizeof o189c);
    sys.declare(sc);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o6e, sizeof o6e);
        lab::fill(c.rng, cam, sizeof cam);
        lab::fill(c.rng, o170c, sizeof o170c);
        lab::fill(c.rng, o186, sizeof o186);
        lab::fill(c.rng, o189c, sizeof o189c);
        lab::putp(o6e, 0, v6e.slot);
        lab::putp(cam, 0, vcam.slot);
        lab::putp(o170c, 0, v170c.slot);
        lab::putp(o186, 0, v186.slot);
        lab::putp(o189c, 0, v189c.slot);
        lab::putp(self, 0x6E, o6e);
        lab::putp(self, 0x186, o186);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, o170c);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) == 0 ? nullptr : (void*)o189c);
        g_uhg_0d10_cam = c.rng.below(3) == 0 ? nullptr : (void*)cam;
        g_uhg_0d10_r = c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u);
        g_uhg_0d10_v24zero = c.rng.below(4) == 0;
        if (c.rng.below(3) == 0) lab::put32(self, 0x8A, 0);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return h2::impl::ZHM2ScopeCamera_EnterBinocularMode(self, nullptr); });
    }
}
