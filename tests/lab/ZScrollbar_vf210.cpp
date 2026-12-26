// Differential test: ZScrollbar_vf210 (0x004C0230) against the original code. EAX (the slot-204 result, random full EAX) is compared in all 32 bits.
//
// Global fixture: 0x006A8C64 (lab::SysIf), read once. Mocks:
//   0x00424330 GeomRefToPtr (1 arg): logs helper (= [g_pSysInterface+0x98]) and the value; returns the object R or 0 (1 in 5). R+8 holds a pointer Q whose floats at +0x40 + 4*i are the
//   __ftol input (i = this+0xA4, 0..7).
//   0x005A145C __ftol (value in ST0, plain RET): NAKED stub, pops ST0, logs it as a double (checks the FLD bit for bit), returns a scripted full EAX (stored whole into this+0xC4).
//   this slot 170 (no args): returns window X0 on the first call and X1 on the second (counter reset in the lambdas): the second call's receiver must come from the second result.
//   X0/X1 vtable: slot 205 (0x200000, old value, this) and slot 204 (0x200000, new value, this, 0x41200000, 1): MockU32; their logs show which window was used.
//   0x004BE970 (`*ecx = [esp+4]`) is NOT mocked: it fills the 4-byte stack slots for both sides.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollbar_vf210.cpp"

namespace {
uint8_t* g_R = nullptr;
uint8_t* g_X[2] = {nullptr, nullptr};
int g_n = 0;
uint32_t __fastcall M424330(void* self, void*, uint32_t v) {
    lab::rec(0x00424330, self, v);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_R;
}
uint32_t __fastcall M170(void* self, void*) {
    lab::rec(170, self);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_X[(g_n++) & 1];
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
}

LAB_TEST(0x004C0230, 161, ZScrollbar_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C0230;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C0246, 0x004C025C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t R[0x40];
    alignas(16) uint8_t Q[0x80];
    alignas(16) uint8_t X0[0x40], X1[0x40];
    g_R = R; g_X[0] = X0; g_X[1] = X1;
    lab::MockVT vt, vtX;
    vt.set(170, (void*)&M170);
    vtX.set(205, (void*)&lab::MockU32<205, U, U, U>::fn);
    vtX.set(204, (void*)&lab::MockU32<204, U, U, U, U, U>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(R, sizeof R);
    sc.add(Q, sizeof Q);
    sc.add(X0, sizeof X0);
    sc.add(X1, sizeof X1);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, Q, sizeof Q);
        lab::fill(c.rng, X0, sizeof X0);
        lab::fill(c.rng, X1, sizeof X1);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(R, 8, Q);
        lab::putp(X0, 0, vtX.slot);
        lab::putp(X1, 0, vtX.slot);
        lab::put32(self, 0xA4, c.rng.below(8));
        for (uint32_t j = 0; j < 8; ++j) lab::put32(Q, 0x40 + 4 * j, lab::specialF32(c.rng));
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, a); }, [&] { g_n = 0; return h2::impl::ZScrollbar_vf210(self, nullptr, a); });
    }
    g_R = nullptr;
}
