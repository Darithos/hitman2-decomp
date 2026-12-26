// Differential test: FUN_005bb310 (0x005BB310) against the original code. __thiscall, no stack arguments (plain RET); the EAX at the RET is leftover (the last callee result / pointer / shifted flags): all 32 bits compared.
// Object graph: this -> [+0x50] parent (bit 0x400 of its [+0x3C] mostly clear), parent -> [+0x54] G, G -> [+8] H (the ECX of 0x005BDAC0); this -> [+0x54] child c (vtable slot 10 (+0x28, 1 arg); [c+0xC] -> flag object, dword +0x23 bit
// 0x100000), c -> [+0x50] list n0 -> [+0x60] n1 -> [+0x60] n2 -> 0. Mocks (plain __fastcall, results from the logged random stream): 0x005BBFA0 (mocked at 0x005BB33B, thiscall 2 args RET 8: also REWRITES [this+0x3C] with random bits so that the
// 0x200C00 / 0x40000 / low-byte conditions are reached), 0x005BDAC0 (0x005BB369: returns the holder object with slot 191 (+0x2FC, 1 arg) or 0), 0x005BE4D0 (0x005BB382), the recursion 0x005BB310 (0x005BB3C3) and 0x005BAA80 (0x005BB3DC, 1 arg, RET 4; a NAKED
// pass-through that returns its entry EAX in half of the cases: callee-EAX rule, the original's EAX at that call is [this+0x54] or the last recursion result).
// Not driven: [this+0x50] == 0 and G == 0 (fault in the original too).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005bb310.cpp"

namespace {
alignas(16) uint8_t Tbb_self[0x80], Tbb_par[0x80], Tbb_G[0x80], Tbb_H[0x80], Tbb_c[0x80], Tbb_F[0x40], Tbb_n[3][0x80], Tbb_hold[0x20];
lab::MockVT Tbb_cvt, Tbb_hvt;
uint32_t __fastcall Tbb_M5bbfa0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0u, self, a, b);
    uint32_t v = lab::ret32();
    if (v & 8) v &= ~0x200C00u;
    if (v & 16) v |= 0x40000u;
    if (v & 32) v |= 0x400u;
    lab::put32(self, 0x3C, v);
    return lab::ret32();
}
uint32_t __fastcall Tbb_M5bdac0(void* self, void*) {
    lab::rec(0x005BDAC0u, self);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tbb_hold));
}
uint32_t __fastcall Tbb_M5be4d0(void* self, void*) { lab::rec(0x005BE4D0u, self); return lab::ret32(); }
uint32_t __fastcall Tbb_Mrec(void* self, void*) { lab::rec(0x005BB310u, self); return lab::ret32(); }
// 0x005BAA80 (thiscall, 1 arg, RET 4) can return without writing EAX (callee-EAX rule): a NAKED mock that logs ECX, the argument and its ENTRY EAX and returns the entry EAX
// unchanged, with AL patched, or a scripted value (random choice), so the test fails when the body does not preload EAX like the original.
uint32_t __cdecl Tbb_H5baa80(void* self, uint32_t a, uint32_t eaxIn) {
    lab::rec(0x005BAA80u, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: case 1: return eaxIn;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void Tbb_M5baa80() {
    __asm {
        push edx
        push eax
        push dword ptr [esp + 12]
        push ecx
        call Tbb_H5baa80
        add  esp, 12
        pop  edx
        ret  4
    }
}
uint32_t __fastcall Tbb_M10(void* self, void*, uint32_t a) { lab::rec(10u, self, a); return lab::ret32(); }
uint32_t __fastcall Tbb_M191(void* self, void*, void* a) { lab::rec(191u, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005BB310, 211, FUN_005bb310) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BB310;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&Tbb_M5bbfa0);
    cm.mock(0x005BDAC0, (void*)&Tbb_M5bdac0);
    cm.mock(0x005BE4D0, (void*)&Tbb_M5be4d0);
    cm.mock(0x005BB310, (void*)&Tbb_Mrec);
    cm.mock(0x005BAA80, (void*)&Tbb_M5baa80);
    cm.sites({0x005BB33B, 0x005BB369, 0x005BB382, 0x005BB3C3, 0x005BB3DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tbb_cvt.set(10, (void*)&Tbb_M10);
    Tbb_hvt.set(191, (void*)&Tbb_M191);
    lab::Scene sc;
    sc.add(Tbb_self, sizeof Tbb_self);
    sc.add(Tbb_par, sizeof Tbb_par);
    sc.add(Tbb_G, sizeof Tbb_G);
    sc.add(Tbb_H, sizeof Tbb_H);
    sc.add(Tbb_c, sizeof Tbb_c);
    sc.add(Tbb_F, sizeof Tbb_F);
    for (auto& n : Tbb_n) sc.add(n, sizeof n);
    sc.add(Tbb_hold, sizeof Tbb_hold);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, Tbb_self, sizeof Tbb_self);
        lab::fill(c.rng, Tbb_par, sizeof Tbb_par);
        lab::fill(c.rng, Tbb_G, sizeof Tbb_G);
        lab::fill(c.rng, Tbb_H, sizeof Tbb_H);
        lab::fill(c.rng, Tbb_c, sizeof Tbb_c);
        lab::fill(c.rng, Tbb_F, sizeof Tbb_F);
        for (auto& n : Tbb_n) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, Tbb_hold, sizeof Tbb_hold);
        lab::putp(Tbb_c, 0, Tbb_cvt.slot);
        lab::putp(Tbb_hold, 0, Tbb_hvt.slot);
        lab::putp(Tbb_self, 0x50, Tbb_par);
        lab::putp(Tbb_par, 0x54, Tbb_G);
        lab::putp(Tbb_G, 0x8, Tbb_H);
        lab::putp(Tbb_self, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)Tbb_c);
        lab::putp(Tbb_c, 0xC, Tbb_F);
        lab::putp(Tbb_c, 0x50, c.rng.below(4) == 0 ? nullptr : (void*)Tbb_n[0]);
        lab::putp(Tbb_n[0], 0x60, c.rng.below(3) == 0 ? nullptr : (void*)Tbb_n[1]);
        lab::putp(Tbb_n[1], 0x60, c.rng.below(3) == 0 ? nullptr : (void*)Tbb_n[2]);
        lab::put32(Tbb_n[2], 0x60, 0);
        uint32_t f = c.rng.u32();
        if (c.rng.below(4) != 0) f |= 0x400u; else f &= ~0x400u;
        if (c.rng.below(2)) f &= ~0x200C00u | 0x400u;
        if (c.rng.below(2)) f |= 0x40000u;
        lab::put32(Tbb_self, 0x3C, f);
        uint32_t pf = c.rng.u32();
        if (c.rng.below(4) != 0) pf &= ~0x400u; else pf |= 0x400u;
        lab::put32(Tbb_par, 0x3C, pf);
        if (c.rng.below(3) == 0) lab::put32(Tbb_self, 0x64, 0);
        lab::put32(Tbb_F, 0x23, c.rng.u32() | (c.rng.below(2) ? 0x100000u : 0u));
        if (c.rng.below(2)) Tbb_F[0x25] &= ~0x10;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tbb_self); }, [&] { return h2::impl::FUN_005bb310(Tbb_self, nullptr); });
    }
}
