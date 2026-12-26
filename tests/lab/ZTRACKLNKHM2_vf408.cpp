// Differential test: ZTRACKLNKHM2_vf408 (0x0050AF00) against the original code. EAX is compared in full on every path (the stored field, or the vf70 result).
// Global fixture: 0x006A8C64 (lab::SysIf; read twice on the main path: the 0x0050A990 mock sometimes RE-POINTS the global to a second system interface, the global is reset every case).
// Mocks: 0x0050A990 and 0x004206E0 (direct); this slots 203 (AL result with random upper bits), 131, 135 (full EAX stored in this+0x7A9), 70; system interface slot 73 returns a scripted
// FLOAT in ST0 (boundary values around the .rdata constant 0x0063B864).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf408.cpp"

namespace {
lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
float g_fret = 0.0f;
uint32_t __fastcall M50A990(void* self, void*) {
    lab::rec(0x0050A990, self);
    if (lab::ret32() & 2) g_sc->globalPtr(0x006A8C64, g_sys2, 0);          // re-point g_pSysInterface for the second read
    return lab::ret32();
}
float __fastcall M73(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(73, self, a, b);
    return g_fret;
}
}

LAB_TEST(0x0050AF00, 174, ZTRACKLNKHM2_vf408) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050AF00;
    lab::CallMocks cm;
    cm.mock(0x0050A990, (void*)&M50A990);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050AF76, 0x0050AF9D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    lab::MockVT vtS;
    vtS.set(203, (void*)&lab::MockBool<203, uint32_t, uint32_t, uint32_t>::fn);
    vtS.set(131, (void*)&lab::MockU32<131>::fn);
    vtS.set(135, (void*)&lab::MockU32<135, uint32_t, uint32_t>::fn);
    vtS.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys, sys2;
    sys.vt.set(73, (void*)&M73);
    sys2.vt.set(73, (void*)&M73);
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    const uint32_t konst = lab::get32((const void*)0x0063B864, 0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(self, 0, vtS.slot);
        if (c.rng.below(3) != 0) lab::put32(self, 0x7A9, 0);              // the main path; otherwise the stored non-zero field is returned
        switch (c.rng.below(6)) {                                         // the float compared with the constant
            case 0: { const uint32_t b = konst; memcpy(&g_fret, &b, 4); break; }
            case 1: { const uint32_t b = konst + 1; memcpy(&g_fret, &b, 4); break; }
            case 2: { const uint32_t b = konst - 1; memcpy(&g_fret, &b, 4); break; }
            case 3: { const uint32_t b = lab::specialF32(c.rng); memcpy(&g_fret, &b, 4); break; }
            default: g_fret = c.rng.f(-50.0f, 50.0f); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf408(self, nullptr); });
    }
}
