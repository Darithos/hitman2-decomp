// Differential test: ZTRACKLNKHM2_vf381 (0x0050AFB0) against the original code. EAX is compared in full (0 when vf337 returns 0, else the result of slot 408).
// Global fixture: 0x006A8C64 (lab::SysIf) is read three to five times; the direct mocks and the slot mocks sometimes RE-POINT it to a second system interface (reset every case), so every
// individual read shows up in the call log (the ECX of 0x00424310 / 0x004206E0 / 0x00424330 and the receiver of the float query).
// Mocks: direct 0x0046A700 (4 args: logs the clamped float), 0x00424310, 0x004206E0, 0x00424330, 0x00481420, 0x00481440; this slots 337, 383, 72, 309, 305, 308, 408; linked objects slots 115 (AL)
// and 207 (logs the converted integer: fmul [0x00640844] + the real 0x005A145C float->int); system interface slot 73 returns a FLOAT in ST0 (scripted, incl. huge values and NaNs).
// 0x005A145C is NOT mocked (the real CRT conversion runs on both sides).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf381.cpp"

namespace {
lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
float g_fret = 0.0f;
void Maybe() { if (lab::ret32() % 5 == 0) g_sc->globalPtr(0x006A8C64, g_sys2, 0); }     // re-point g_pSysInterface (the original may read it again)
uint32_t __fastcall M424310(void* self, void*, uint32_t a) { lab::rec(0x00424310, self, a); Maybe(); return lab::ret32(); }
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x004206E0, self, a, b, c, d); Maybe(); return lab::ret32(); }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); Maybe(); return lab::ret32(); }
uint32_t __fastcall M481420(void* self, void*) { lab::rec(0x00481420, self); Maybe(); return lab::ret32(); }
uint32_t __fastcall M481440(void* self, void*) { lab::rec(0x00481440, self); Maybe(); return lab::ret32(); }
uint32_t __fastcall S305(void* self, void*, uint32_t a) { lab::rec(305, self, a); Maybe(); return lab::ret32(); }
uint32_t __fastcall S115(void* self, void*, uint32_t a) { lab::rec(115, self, a); Maybe(); return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() % 4 != 0 ? 1u : 0u); }
float __fastcall M73(void* self, void*, uint32_t a, uint32_t b) { lab::rec(73, self, a, b); Maybe(); return g_fret; }
void* g_o1 = nullptr;
void* g_altVt = nullptr;
// slot 383 takes NO arguments (the real 0x00463AB0 is RET 0) and slot 72 takes THREE (0x0043E420 is RET 0xC): arity from the real RET n, not from the caller's pushes
uint32_t __fastcall S383(void* self, void*) { lab::rec(383, self); if (lab::ret32() % 3 == 0) lab::putp(self, 0, g_altVt); return lab::ret32(); }   // may swap the vtable of this: vt[72] was read BEFORE
uint32_t __fastcall A72(void* self, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(1072, self, a, b, c); return lab::ret32(); }
void* g_o2 = nullptr;
uint32_t __fastcall S309(void* self, void*) { lab::rec(309, self); Maybe(); return lab::ret32() % 4 ? (uint32_t)(uintptr_t)g_o1 : 0u; }
uint32_t __fastcall S308(void* self, void*) { lab::rec(308, self); Maybe(); return lab::ret32() % 4 ? (uint32_t)(uintptr_t)g_o2 : 0u; }
}

LAB_TEST(0x0050AFB0, 388, ZTRACKLNKHM2_vf381) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050AFB0;
    lab::CallMocks cm;
    cm.mock(0x0046A700, (void*)&lab::MockU32<0x0046A700, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00481420, (void*)&M481420);
    cm.mock(0x00481440, (void*)&M481440);
    cm.sites({0x0050AFF4, 0x0050B008, 0x0050B02A, 0x0050B046, 0x0050B066, 0x0050B0C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t o1[0x40];
    alignas(16) uint8_t o2[0x40];
    lab::MockVT vtS, vtO;
    vtS.set(337, (void*)&lab::MockZ<337>::fn);
    vtS.set(383, (void*)&S383);
    vtS.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    vtS.set(309, (void*)&S309);
    vtS.set(305, (void*)&S305);
    vtS.set(308, (void*)&S308);
    vtS.set(408, (void*)&lab::MockU32<408>::fn);
    vtO.set(115, (void*)&S115);
    vtO.set(207, (void*)&lab::MockU32<207, uint32_t>::fn);
    lab::MockVT vtAlt = vtS;                                              // same methods, but slot 72 differs: a late read of the vtable would call it
    vtAlt.set(72, (void*)&A72);
    g_altVt = vtAlt.slot;
    g_o1 = o1;
    g_o2 = o2;
    lab::SysIf sys, sys2;
    sys.vt.set(73, (void*)&M73);
    sys2.vt.set(73, (void*)&M73);
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    const uint32_t konst = lab::get32((const void*)0x0063B7E8, 0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(self, 0, vtS.slot);
        lab::putp(o1, 0, vtO.slot);
        lab::putp(o2, 0, vtO.slot);
        switch (c.rng.below(8)) {                                         // the float the original converts: boundary and huge values
            case 0: g_fret = 0.0f; break;
            case 1: { const uint32_t b = lab::specialF32(c.rng); memcpy(&g_fret, &b, 4); break; }
            case 2: g_fret = 1.0e30f; break;
            case 3: g_fret = -1.0e30f; break;
            default: g_fret = c.rng.f(-500.0f, 500.0f); break;
        }
        uint32_t a3;                                                      // the clamped float: equal to the constant, +-1 ulp, NaNs, random
        switch (c.rng.below(6)) {
            case 0: a3 = konst; break;
            case 1: a3 = konst + 1; break;
            case 2: a3 = konst - 1; break;
            case 3: a3 = lab::specialF32(c.rng); break;
            default: a3 = c.rng.u32(); break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZTRACKLNKHM2_vf381(self, nullptr, a1, a2, a3, a4); });
    }
}
