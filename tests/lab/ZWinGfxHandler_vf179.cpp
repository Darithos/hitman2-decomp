// Differential test: ZWinGfxHandler_vf179 (0x004BC4E0, RET 0x18) against the original code. EVERY virtual method is a NAKED mock that logs (tag, ECX, the ENTRY EAX, all stack arguments), so the
// log compare checks the EAX at each call and every argument (the floats travel as raw bits); results are exact pointers where the original dereferences them (R1 from a1's slot 158, R2 from this's
// slot 176, R4 from slot 178, R7 / R8 from slot 177 - told apart by the last argument 0x21 / 0x22; each null with some probability), pass-through / partial-AL / random full EAX elsewhere.
// The three vf29 mocks log the three floats behind their pointer argument and then scribble over the whole 12-byte room. __ftol (0x005A145C) runs for REAL in both, so the float values
// (random in +-3000, NaN, inf, huge: indefinite integer) drive the x87 paths; the two non-compared NULL-dereference combinations (R7 == 0 with R8 == 0, R7 != 0 with R8 == 0) are NOT driven: they fault in the
// original and in the reimplementation at the same instruction (page 0 cannot be mapped), and every instruction of the original is executed on the valid paths anyway.
// Global fixture: 0x006A8C64 (sysif.h; +0x64 / +0x68 are read as 32-bit ints). Run at FNLAB_PC=24, 53, 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZWinGfxHandler_vf179.cpp"

namespace {
uint32_t g_R1, g_R2, g_R4, g_R7, g_R8;
uint8_t* g_self;
void* g_vtTB;

uint32_t valueResult(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl HGen(uint32_t tag, uint32_t nargs, void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(tag);
    lab::g_env.log.push_back((uint32_t)(uintptr_t)ecxv);
    lab::g_env.log.push_back(eaxIn);
    if (tag != 29) for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);        // tag 29: the argument is a stack address (logged by contents below)
    if ((tag == 176 || tag == 178 || tag == 177) && lab::ret32() % 4 == 0) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_vtTB);      // later vtable reads must see table B (tags + 0x1000)
    if (tag == 177 && a[3] == 0x21u && lab::ret32() % 3 == 0) lab::put32(g_self, 0x98, lab::ret32());     // [this+0x98] is re-read for the second call
    switch (tag & 0xFFFu) {
        case 158: return g_R1;
        case 176: return g_R2;
        case 178: return g_R4;
        case 177: return a[3] == 0x21u ? g_R7 : g_R8;
        case 29: {                                                             // pointer to 3 floats: log them, then scribble over the whole 12-byte room
            uint8_t* v = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a[0]));
            for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(v, 4 * k));
            for (int k = 0; k < 3; ++k) lab::put32(v, 4 * k, lab::ret32());
            return valueResult(eaxIn);
        }
        default: return valueResult(eaxIn);
    }
}
#define NMOCK(NAME, TAG, NARGS, RETN)                                                                                         \
    __declspec(naked) void NAME() {                                                                                           \
        __asm lea edx, [esp + 4] __asm push edx __asm push eax __asm push ecx __asm push NARGS __asm push TAG __asm call HGen \
        __asm add esp, 20 __asm ret RETN                                                                                      \
    }
NMOCK(M158, 158, 4, 16)
NMOCK(M176, 176, 3, 12)
NMOCK(M178, 178, 4, 16)
NMOCK(M177, 177, 4, 16)
NMOCK(M176b, 0x1000 + 176, 3, 12)
NMOCK(M178b, 0x1000 + 178, 4, 16)
NMOCK(M177b, 0x1000 + 177, 4, 16)
NMOCK(M127, 127, 1, 4)
NMOCK(M29, 29, 1, 4)
NMOCK(M145, 145, 3, 12)
NMOCK(M143, 143, 1, 4)

uint32_t pickFloat(lab::Rng& r) {
    if (r.below(3) == 0) return lab::specialF32q(r);
    const float f = r.f(-3000.0f, 3000.0f);
    uint32_t b; memcpy(&b, &f, 4); return b;
}
} // namespace

LAB_TEST(0x004BC4E0, 601, ZWinGfxHandler_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BC4E0;
    alignas(16) uint8_t self[0x100], a1obj[0x40], Z[0x40], R1[0x40], R2[0x40], Q2[0x80], R4[0x40], Q4[0x80], R7[0x40], R8[0x40];
    lab::MockVT vtT, vtA1, vtR1, vtR2, vtR4, vtR78;
    vtT.set(176, (void*)&M176); vtT.set(178, (void*)&M178); vtT.set(177, (void*)&M177);
    lab::MockVT vtTB;
    vtTB.set(176, (void*)&M176b); vtTB.set(178, (void*)&M178b); vtTB.set(177, (void*)&M177b);
    g_self = self; g_vtTB = vtTB.slot;
    vtA1.set(158, (void*)&M158);
    vtR1.set(127, (void*)&M127); vtR1.set(29, (void*)&M29);
    vtR2.set(145, (void*)&M145); vtR2.set(143, (void*)&M143);
    vtR4.set(145, (void*)&M145);
    vtR78.set(29, (void*)&M29);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(a1obj, sizeof a1obj); sc.add(Z, sizeof Z); sc.add(R1, sizeof R1); sc.add(R2, sizeof R2);
    sc.add(Q2, sizeof Q2); sc.add(R4, sizeof R4); sc.add(Q4, sizeof Q4); sc.add(R7, sizeof R7); sc.add(R8, sizeof R8);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, a1obj, sizeof a1obj); lab::fill(c.rng, Z, sizeof Z); lab::fill(c.rng, R1, sizeof R1);
        lab::fill(c.rng, R2, sizeof R2); lab::fill(c.rng, Q2, sizeof Q2); lab::fill(c.rng, R4, sizeof R4); lab::fill(c.rng, Q4, sizeof Q4);
        lab::fill(c.rng, R7, sizeof R7); lab::fill(c.rng, R8, sizeof R8);
        sys.fill(c.rng);
        lab::putp(self, 0, vtT.slot); lab::putp(a1obj, 0, vtA1.slot); lab::putp(R1, 0, vtR1.slot); lab::putp(R2, 0, vtR2.slot);
        lab::putp(R4, 0, vtR4.slot); lab::putp(R7, 0, vtR78.slot); lab::putp(R8, 0, vtR78.slot);
        lab::putp(a1obj, 8, Z); lab::putp(R2, 8, Q2); lab::putp(R4, 8, Q4);
        lab::put32(Z, 0x24, pickFloat(c.rng)); lab::put32(Z, 0x28, pickFloat(c.rng));
        lab::put32(Q2, 0x44, pickFloat(c.rng));
        lab::put32(Q4, 0x40, pickFloat(c.rng)); lab::put32(Q4, 0x44, pickFloat(c.rng));
        if (c.rng.coin()) { lab::put32(sys.blk, 0x64, c.rng.below(10000) - 5000); lab::put32(sys.blk, 0x68, c.rng.below(10000) - 5000); }
        g_R1 = c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)R1;
        g_R2 = c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)R2;
        g_R4 = c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)R4;
        g_R7 = c.rng.below(5) < 2 ? 0u : (uint32_t)(uintptr_t)R7;
        g_R8 = (uint32_t)(uintptr_t)R8;                                       // (R7, R8) = (0, obj) -> release; (obj, obj) -> success; the faulting combinations are not driven
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1obj, a2, a3, a4, a5, a6); },
                  [&] { return h2::impl::ZWinGfxHandler_vf179(self, nullptr, a1obj, a2, a3, a4, a5, a6); });
    }
}
