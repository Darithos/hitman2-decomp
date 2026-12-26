// FUN_004132c0 -- 0x004132C0 -- sysinputhaptics.cpp (vtable slot only: the one reference is the data word at 0x0063BD50; no direct caller): per-frame update of an
// analog input device object from the global input state that FUN_0040c2f0 / FUN_0040bd60 compute. Copies the integrated positions (scaled by this->f(+0xA3)), the shaped
// speeds, the angles and the per-button states into the object, derives a set of "pressed / direction / auto-repeat" bytes, adds the speeds to two system floats and sets two
// bits of the system byte [g_pSysInterface+0x80D].
//
//   uint32_t __thiscall FUN_004132c0(void);   // ECX = this (read first), no stack arguments, plain RET
//
//   rec = this->p(+0x7F);  dev = rec->p(+4);  if (!dev) return rec;                   // EAX = rec (the pointer, full)
//   0x0040C2F0(dev in ECX: unread by it);  0x0040BD60();                              // update the global input state
//   i(+0x12/+0x16/+0x1A) = _ftol(i5A60/i5A64/i5A68 * f(+0xA3));  f(+0x1E/+0x22/+0x26) = f5A6C/f5A70/f5A74 * f(+0xA3);
//   copy f58BC, f5A50, f58CC, f58B8, f5A54, f58DC to +0x2A..+0x3E;
//   for (i < 5) { b(+0x56+i) = b5888[i];  i(+0x42+4i) = (i5860[i] > 0);  b(+0x5B+i) = b68344C[i]; }    for (j < 4) b(+0x60+j) = rec->p(+4)->b(+0x3C1+j) (re-read);
//   n = ++i(+0x6D);  solo = b588B && b588C && !b5888 && !b5889 && !b588A;  b(+0x64) = solo;
//   b(+0x65) = f5A80 < 0;  b(+0x66) = f5A80 > 0;  b(+0x67/+0x68) = the same && b5889;
//   b(+0x69/+0x6A) = f5A88 <0 / >0 && !solo && n % _ftol(f(+0x87)) == 0;  b(+0x6B/+0x6C) = f5A84 <0 / >0 && !solo && n % _ftol(f(+0x83)) == 0;
//   b(+0x71/+0x72) = f5A8C <0 / >0 && solo && n % _ftol(f(+0x8B)) == 0;   b(+0x73) / b(+0x78..+0x7E) = button combinations of b5888..b588C;
//   b(+0x74/+0x75) = f5A78 <0 / >0;  b(+0x76/+0x77) = f5A7C <0 / >0;
//   sys->f(+0x7E4) += f5A6C * f(+0xA3);  sys->f(+0x7E8) += f5A70 * f(+0xA3);   (sys re-read from 0x006A8C64 each time)
//   sys->b(+0x80D) bit 7 = (i5864 > 0);  then (i5864, sys re-read) bit 5 = (i5864 > 0);
//   EAX = (first i5864 & 0xFFFFFF00) | the byte read back at sys+0x80D before the second write.
//
// The x87 work stays x87 in small naked helpers (the brief: compares stay `fcomp` + `fnstsw ax` + the original's `test ah` / `jp` reading): `fild ; fmul ; call _ftol`,
// `fld ; call _ftol`, `fld ; fmul ; fstp`, `fld ; fmul ; fadd ; fstp` and the two compares against the .rdata 0.0 at 0x0063B7F0 (`test ah,5` -> setnp = "below",
// `test ah,0x41` -> sete = "above"). _ftol 0x005A145C is called from the helpers through a pushad resolver and `call dword ptr [FUN_004132c0_tgt]`.
// Alignment filler not reproduced: `lea ecx,[ecx]` at 0x0041337D (3 bytes, executed, before the first loop).
// Verified in the function lab (tests/lab/FUN_004132c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t FUN_004132c0_tgt;
uintptr_t __cdecl FUN_004132c0_ResolveH(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): resolves a (lab-mockable) original address into FUN_004132c0_tgt; EVERY register is preserved.
__declspec(naked) void __stdcall FUN_004132c0_Resolve(uintptr_t /*a*/) {
    __asm {
        pushad
        push dword ptr [esp + 36]
        call FUN_004132c0_ResolveH
        add  esp, 4
        mov  dword ptr [FUN_004132c0_tgt], eax
        popad
        ret  4
    }
}
// fild dword ptr [i] ; fmul dword ptr [f] ; call _ftol  (0x004132DB..0x004132E7 and the two like it)
__declspec(naked) int32_t __fastcall FUN_004132c0_FildMulFtol(const void* /*i*/, const void* /*f*/) {
    __asm {
        push  0x005A145C
        call  FUN_004132c0_Resolve
        fild  dword ptr [ecx]
        fmul  dword ptr [edx]
        call  dword ptr [FUN_004132c0_tgt]
        ret
    }
}
// fld dword ptr [f] ; call _ftol  (0x004134A1..0x004134A7 and the five like it)
__declspec(naked) int32_t __fastcall FUN_004132c0_FldFtol(const void* /*f*/) {
    __asm {
        push  0x005A145C
        call  FUN_004132c0_Resolve
        fld   dword ptr [ecx]
        call  dword ptr [FUN_004132c0_tgt]
        ret
    }
}
// fld dword ptr [a] ; fmul dword ptr [b] ; fstp dword ptr [dst]  (0x00413317..0x00413341)
__declspec(naked) void __fastcall FUN_004132c0_MulStore(const void* /*a*/, const void* /*b*/, void* /*dst*/) {
    __asm {
        mov   eax, dword ptr [esp + 4]
        fld   dword ptr [ecx]
        fmul  dword ptr [edx]
        fstp  dword ptr [eax]
        ret   4
    }
}
// fld dword ptr [a] ; fmul dword ptr [b] ; fadd dword ptr [dst] ; fstp dword ptr [dst]  (0x004137EE..0x00413822)
__declspec(naked) void __fastcall FUN_004132c0_MulAddStore(const void* /*a*/, const void* /*b*/, void* /*dst*/) {
    __asm {
        mov   eax, dword ptr [esp + 4]
        fld   dword ptr [ecx]
        fmul  dword ptr [edx]
        fadd  dword ptr [eax]
        fstp  dword ptr [eax]
        ret   4
    }
}
// fld dword ptr [a] ; fcomp dword ptr [0x0063B7F0] (0.0) ; fnstsw ax ; test ah,5 ; jp -> 0 : 1 for "a < 0" (unordered = 0)
__declspec(naked) uint32_t __fastcall FUN_004132c0_Below0(const void* /*a*/) {
    __asm {
        fld   dword ptr [ecx]
        fcomp dword ptr ds:[0x63b7f0]
        fnstsw ax
        test  ah, 0x5
        setnp al
        movzx eax, al
        ret
    }
}
// fld dword ptr [a] ; fcomp dword ptr [0x0063B7F0] (0.0) ; fnstsw ax ; test ah,0x41 ; jnz -> 0 : 1 for "a > 0" (unordered = 0)
__declspec(naked) uint32_t __fastcall FUN_004132c0_Above0(const void* /*a*/) {
    __asm {
        fld   dword ptr [ecx]
        fcomp dword ptr ds:[0x63b7f0]
        fnstsw ax
        test  ah, 0x41
        sete  al
        movzx eax, al
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_004132c0(void* self, void* /*edx*/) {
    void* const rec = h2::rdp(self, 0x7F);
    void* const dev = h2::rdp(rec, 4);
    if (!dev) return (uint32_t)(uintptr_t)rec;
    h2::callThis<void>(0x0040C2F0, dev);
    h2::callCdecl<void>(0x0040BD60);

    uint8_t* const s = static_cast<uint8_t*>(self);
    const void* const scale = s + 0xA3;
    h2::wr<int32_t>(self, 0x12, FUN_004132c0_FildMulFtol(h2::gaddr(0x006A5A60), scale));
    h2::wr<int32_t>(self, 0x16, FUN_004132c0_FildMulFtol(h2::gaddr(0x006A5A64), scale));
    h2::wr<int32_t>(self, 0x1A, FUN_004132c0_FildMulFtol(h2::gaddr(0x006A5A68), scale));
    FUN_004132c0_MulStore(h2::gaddr(0x006A5A6C), scale, s + 0x1E);
    FUN_004132c0_MulStore(h2::gaddr(0x006A5A70), scale, s + 0x22);
    FUN_004132c0_MulStore(h2::gaddr(0x006A5A74), scale, s + 0x26);
    h2::wr<uint32_t>(self, 0x2A, h2::g<uint32_t>(0x006A58BC));
    h2::wr<uint32_t>(self, 0x2E, h2::g<uint32_t>(0x006A5A50));
    h2::wr<uint32_t>(self, 0x32, h2::g<uint32_t>(0x006A58CC));
    h2::wr<uint32_t>(self, 0x36, h2::g<uint32_t>(0x006A58B8));
    h2::wr<uint32_t>(self, 0x3A, h2::g<uint32_t>(0x006A5A54));
    h2::wr<uint32_t>(self, 0x3E, h2::g<uint32_t>(0x006A58DC));

    for (uint32_t i = 0; i < 5; ++i) {
        h2::wr<uint8_t>(self, 0x56 + i, h2::g<uint8_t>(0x006A5888 + i));
        h2::wr<uint32_t>(self, 0x42 + 4 * i, h2::g<int32_t>(0x006A5860 + 4 * i) > 0 ? 1u : 0u);
        h2::wr<uint8_t>(self, 0x5B + i, h2::g<uint8_t>(0x0068344C + i));
    }
    for (uint32_t j = 0; j < 4; ++j) h2::wr<uint8_t>(self, 0x60 + j, h2::rd<uint8_t>(h2::rdp(h2::rdp(self, 0x7F), 4), 0x3C1 + j));

    const int32_t n = h2::rd<int32_t>(self, 0x6D) + 1;
    h2::wr<int32_t>(self, 0x6D, n);
    // the five button flags 0x006A5888..0x006A588C, read in the original's order for each combination
    auto b = [](uint32_t k) -> bool { return h2::g<uint8_t>(0x006A5888 + k) != 0; };
    const bool solo = b(3) && b(4) && !b(0) && !b(1) && !b(2);
    h2::wr<uint8_t>(self, 0x64, solo ? 1 : 0);
    auto below = [](uintptr_t g) -> bool { return FUN_004132c0_Below0(h2::gaddr(g)) != 0; };
    auto above = [](uintptr_t g) -> bool { return FUN_004132c0_Above0(h2::gaddr(g)) != 0; };
    // n is a multiple of _ftol(this->f(off)) (cdq ; idiv)
    auto every = [&](uint32_t off) -> bool { const int32_t d = FUN_004132c0_FldFtol(s + off); return n % d == 0; };
    h2::wr<uint8_t>(self, 0x65, below(0x006A5A80) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x66, above(0x006A5A80) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x67, (below(0x006A5A80) && b(1)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x68, (above(0x006A5A80) && b(1)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x69, (below(0x006A5A88) && !solo && every(0x87)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x6A, (above(0x006A5A88) && !solo && every(0x87)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x6B, (below(0x006A5A84) && !solo && every(0x83)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x6C, (above(0x006A5A84) && !solo && every(0x83)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x71, (below(0x006A5A8C) && solo && every(0x8B)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x72, (above(0x006A5A8C) && solo && every(0x8B)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x73, (!b(1) && !b(2) && b(0) && b(3) && b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x74, below(0x006A5A78) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x75, above(0x006A5A78) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x76, below(0x006A5A7C) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x77, above(0x006A5A7C) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x78, (!b(0) && !b(1) && b(2) && b(3) && b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x79, (!b(0) && b(1) && b(2) && b(3) && b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x7A, (b(0) && !b(1) && !b(2) && !b(3) && !b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x7B, (b(1) && !b(0) && !b(2) && !b(3) && !b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x7C, (b(2) && !b(0) && !b(1) && !b(3) && !b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x7D, (b(3) && !b(0) && !b(1) && !b(2) && !b(4)) ? 1 : 0);
    h2::wr<uint8_t>(self, 0x7E, (b(4) && !b(0) && !b(1) && !b(2) && !b(3)) ? 1 : 0);

    FUN_004132c0_MulAddStore(h2::gaddr(0x006A5A6C), scale, static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x7E4);
    FUN_004132c0_MulAddStore(h2::gaddr(0x006A5A70), scale, static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x7E8);

    const uint32_t v = h2::g<uint32_t>(0x006A5864);
    void* sys = h2::gp(0x006A8C64);
    const uint8_t old7 = h2::rd<uint8_t>(sys, 0x80D);
    h2::wr<uint8_t>(sys, 0x80D, (uint8_t)((old7 & 0x7F) | ((int32_t)v > 0 ? 0x80 : 0)));
    const int32_t w = h2::g<int32_t>(0x006A5864);
    sys = h2::gp(0x006A8C64);
    const uint8_t old5 = h2::rd<uint8_t>(sys, 0x80D);
    h2::wr<uint8_t>(sys, 0x80D, (uint8_t)((old5 & ~0x20) | (w > 0 ? 0x20 : 0)));
    return (v & 0xFFFFFF00u) | old5;
}

} // namespace h2::impl
