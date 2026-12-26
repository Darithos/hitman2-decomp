// Differential test: ZBaseGeom_SetOwnerDraw (0x005BE310, __thiscall, RET 4) against the original code.
// this block G: control [G+0x3C] (random, with 0x200000 / 0x40000 / low byte / 0x200C00 bits forced per case), [G+0x50] -> A ([A+0x54] -> B,
// [B+8] = the 0x005BDAC0 receiver value; never 0: the original reads page 0 there), [G+0x54] extra geom X or 0 ([X+0xC] -> class info whose
// dword at +0x23 has 0x100000 / 0x800000 per case; [X+0x50] child list K1..K3 linked at +0x60), [G+0x5A] word, [G+0x64], [G+0x68].
// Mocks (all __fastcall logging ECX, arities from the callees' RET n): 0x005BAD80 (1), 0x005BB120 (1), 0x005BAA80 (1), 0x005BE4D0 (0),
// 0x005BE310 (1: the recursion), 0x005BBFA0 (2: SetControl, applies (v | a) & ~b to [ECX+0x3C] and toggles 0x400 / 0x800 on a scripted
// draw, so the 0x200C00 test after it goes both ways), 0x005BDAC0 (0: 0 or the container CT), 0x005BB0F0 (0: 0 or the room list L),
// 0x005BF290 (1: decrements the count byte [L+0x1C]: the loop ends through this side effect, rule (z)). CT's vtable: slot 193 (1 arg),
// slot 191 (1 arg, NAKED pass-through: its result is stored). [[g_pSysInterface+0x98]+4] = M (slot 21, 1 arg); [g_pSysInterface+0x170C] =
// P (slot 132, 2 args, NAKED pass-through: EAX of the function). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBaseGeom_SetOwnerDraw.cpp"

namespace {
alignas(16) uint8_t kE310_G[0x80], kE310_A[0x60], kE310_B[0x10], kE310_X[0x60], kE310_CI[0x30], kE310_K[3][0x70], kE310_CT[0x10],
    kE310_L[0x20], kE310_M[0x10], kE310_P[0x10];
uint32_t __cdecl kE310_Pass(uint32_t tag, uint32_t eaxIn, uint32_t ecxIn, uint32_t a, uint32_t b) {
    lab::rec(tag, (void*)(uintptr_t)ecxIn, a, b, eaxIn);
    if (tag == 132 && lab::ret32() % 3 == 0) lab::put32((void*)(uintptr_t)a, 0x68, lab::ret32());   // the prim may change: drives the final `or`
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void kE310_Vf191() { __asm { push 0
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               push 191
                                               call kE310_Pass
                                               add  esp, 20
                                               ret  4 } }
__declspec(naked) void kE310_Vf132() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               push 132
                                               call kE310_Pass
                                               add  esp, 20
                                               ret  8 } }
uint32_t __fastcall kE310_Vf193(void* self, void*, uint32_t a) { lab::rec(193, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_Vf21(void* self, void*, uint32_t a) { lab::rec(21, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_Detach(void* self, void*, uint32_t a) { lab::rec(0x005BAD80, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_Free(void* self, void*, uint32_t a) { lab::rec(0x005BB120, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_Attach(void* self, void*, uint32_t a) { lab::rec(0x005BAA80, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_Assign(void* self, void*) { lab::rec(0x005BE4D0, self); return lab::ret32(); }
uint32_t __fastcall kE310_Rec(void* self, void*, uint32_t a) { lab::rec(0x005BE310, self, a); return lab::ret32(); }
uint32_t __fastcall kE310_SetCtl(uint8_t* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0, self, a, b);
    uint32_t v = (lab::get32(self, 0x3C) | a) & ~b;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) v ^= 0x400u;
    if ((r & 12) == 0) v ^= 0x800u;
    lab::put32(self, 0x3C, v);
    return lab::ret32();
}
uint32_t __fastcall kE310_Cont(void* self, void*) { lab::rec(0x005BDAC0, self); return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)kE310_CT; }
uint32_t __fastcall kE310_List(void* self, void*) { lab::rec(0x005BB0F0, self); return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)kE310_L; }
uint32_t __fastcall kE310_Room(void* self, void*, uint32_t a) {
    lab::rec(0x005BF290, self, a);
    kE310_L[0x1C] = (uint8_t)(kE310_L[0x1C] - 1);
    lab::put32(kE310_L, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005BE310, 433, ZBaseGeom_SetOwnerDraw) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)(uintptr_t)0x005BE310;
    lab::CallMocks cm;
    cm.mock(0x005BAD80, (void*)&kE310_Detach);
    cm.mock(0x005BDAC0, (void*)&kE310_Cont);
    cm.mock(0x005BB0F0, (void*)&kE310_List);
    cm.mock(0x005BF290, (void*)&kE310_Room);
    cm.mock(0x005BB120, (void*)&kE310_Free);
    cm.mock(0x005BBFA0, (void*)&kE310_SetCtl);
    cm.mock(0x005BE4D0, (void*)&kE310_Assign);
    cm.mock(0x005BAA80, (void*)&kE310_Attach);
    cm.mock(0x005BE310, (void*)&kE310_Rec);
    cm.sites({0x005BE331, 0x005BE358, 0x005BE375, 0x005BE392, 0x005BE3B8, 0x005BE3C6, 0x005BE3E1, 0x005BE413, 0x005BE42C, 0x005BE435,
              0x005BE463});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCT, vtM, vtP;
    vtCT.set(193, (void*)&kE310_Vf193);
    vtCT.set(191, (void*)&kE310_Vf191);
    vtM.set(21, (void*)&kE310_Vf21);
    vtP.set(132, (void*)&kE310_Vf132);
    lab::SysIf sys;
    lab::Scene sc;
    uint8_t* blocks[] = {kE310_G, kE310_A, kE310_B, kE310_X, kE310_CI, kE310_K[0], kE310_K[1], kE310_K[2], kE310_CT, kE310_L, kE310_M, kE310_P};
    size_t sizes[] = {sizeof kE310_G, sizeof kE310_A, sizeof kE310_B, sizeof kE310_X, sizeof kE310_CI, 0x70, 0x70, 0x70, sizeof kE310_CT,
                      sizeof kE310_L, sizeof kE310_M, sizeof kE310_P};
    for (int k = 0; k < 12; ++k) sc.add(blocks[k], sizes[k]);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        for (int k = 0; k < 12; ++k) lab::fill(c.rng, blocks[k], sizes[k]);
        sys.fill(c.rng);
        lab::putp(kE310_CT, 0, vtCT.slot);
        lab::putp(kE310_M, 0, vtM.slot);
        lab::putp(kE310_P, 0, vtP.slot);
        lab::putp(sys.engine, 4, kE310_M);
        lab::putp(sys.blk, 0x170C, kE310_P);
        uint32_t ctl = c.rng.u32() & ~0x200C00u;
        if (c.rng.below(2)) ctl |= 0x200000u;
        if (c.rng.below(4)) ctl |= 0x40000u; else ctl &= ~0x40000u;
        if (c.rng.below(4) == 0) ctl &= ~0xFFu;
        if (c.rng.below(6) == 0) ctl |= (c.rng.below(2) ? 0x400u : 0x800u);
        lab::put32(kE310_G, 0x3C, ctl);
        lab::putp(kE310_G, 0x50, kE310_A);
        lab::putp(kE310_A, 0x54, kE310_B);
        lab::put32(kE310_G, 0x64, c.rng.below(2) ? 0u : c.rng.u32());
        lab::put32(kE310_G, 0x68, c.rng.below(4) == 0 ? 0u : c.rng.u32());
        if (c.rng.below(4) == 0) *(uint16_t*)(kE310_G + 0x5A) = 0;
        lab::putp(kE310_G, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)kE310_X);
        lab::putp(kE310_X, 0xC, kE310_CI);
        uint32_t cf = c.rng.u32() & ~0x900000u;
        if (c.rng.below(2)) cf |= 0x100000u;
        if (c.rng.below(3) == 0) cf |= 0x800000u;
        lab::put32(kE310_CI, 0x23, cf);
        const uint32_t nk = c.rng.below(4);
        lab::putp(kE310_X, 0x50, nk ? (void*)kE310_K[0] : nullptr);
        for (uint32_t k = 0; k < 3; ++k) lab::putp(kE310_K[k], 0x60, (k + 1 < nk) ? (void*)kE310_K[k + 1] : nullptr);
        kE310_L[0x1C] = (uint8_t)c.rng.below(4);
        const uint32_t arg = c.rng.u32() & (c.rng.below(2) ? 0xFFFFFF00u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(kE310_G, arg); },
                  [&] { return h2::impl::ZBaseGeom_SetOwnerDraw(kE310_G, nullptr, arg); });
    }
}
