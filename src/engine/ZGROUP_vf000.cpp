// ZGROUP vtable slot 0 -- 0x004409E0 -- (x87) recompute the group's bounding volume from its children: two min/max boxes over the children's (centre +- half size), then the bounding sphere
// (centre, radius) of the first box is stored in the group's geometry object [this+8], and the centre / half size of the second box in this+0x24 / this+0x18.
//
//   uint32_t __thiscall ZGROUP_vf000(ZGROUP* this);        // plain RET; EAX see below
//
//   A = { lo1 = (-1e38 x3), hi1 = (+1e38 x3) }, B = { lo2 = (-1e38 x3), hi2 = (+1e38 x3) }      // 12 dword stores (0xFE967699 / 0x7E967699)
//   if (this->vf9() == 0 && (byte[this+0x14] & 1)) { lo1 = (2500, 0, 2500); hi1 = (-2500, 0, -2500); }   // +0x24, EAX at the call = the vtable pointer; full-EAX test
//   for (L = this+0x50; L; L = L+0x60) {
//       if (AL(0x005BBCA0(L))) continue;                                       // thiscall, no args (flag 0x40000 / payload vf25): only AL tested
//       if (memcmp(0x005BDED0(L) /*name*/, "MOVETOCREATION", 15) == 0) continue;     // repe cmpsb, ECX = 15, against the .data literal 0x00685160
//       if (!AL(0x005BB540(L, &D, &C))) continue;                              // thiscall RET 8: the child's half size D and centre C
//       X = D + C;  Y = D - C;                                                  // FLD D / FADD C (FSUB C), FSTP float
//       0x005C25D0(ECX = lo1, EDX = X); 0x005C2610(ECX = hi1, EDX = Y); 0x005C25D0(lo2, X); 0x005C2610(hi2, Y);   // per-component min/max (register arguments, plain RET)
//   }
//   G = [this+8] (re-read before every call);
//   if (lo1[0] == -1e38f (FCOMP [0x00641A58]; TEST AH,0x44; JP)) { G.0x005BBCE0(0, 0, 0); Y = (0,0,0); G.0x005BA9B0(&Y); r = 0; }
//   else { C = lo1 + hi1; 0x005C1EF0(&C, 0.5f); G.0x005BBD00(&C); C = lo1 - C; G.0x005BA9B0(&C); r = (float)(sqrt(C2*C2 + C1*C1 + C0*C0) + 1.0f); }   // x87 chain, FSTP float arg
//   e = G.0x005BBCC0(r);                                                       // RET 4; writes EAX = r (its argument) on its only path
//   if (lo2[0] == -1e38f) { this[0x18..0x2C] = 0 (six dwords); return (e & 0xFFFF0000) | FNSTSW; }
//   this+0x24 = lo2 + hi2;  0x005C1EF0(this+0x24, 0.5f) [EAX = &lo2 at the call];  this+0x18 = lo2 - (this+0x24);  return EAX of that call;
//
// EAX AT THE RET: (1) lo2 untouched: the FNSTSW AX of the second sentinel compare replaces the low half of EAX = the result of 0x005BBCC0 (which loads its argument into EAX: the float bits of r,
// or 0); (2) otherwise the EAX left by 0x005C1EF0 (FLD/FMUL/FSTP + RET 4: it never writes EAX), i.e. the original's `lea eax,[esp+0x34]` = the address of the local lo2: called through a naked
// thunk that preloads EAX = OUR &lo2 (a stack address of a different frame; callers cannot use it meaningfully). The status word is the live one (same x87 sequence).
// CALLEE-EAX: vf9 (result tested in full) is called through a naked thunk with EAX = the vtable pointer. 0x005BBCA0 / 0x005BB540: only AL is tested and the rest of EAX is overwritten before
// any use (every later path writes EAX through 0x005BBCC0 or lea). 0x005BDED0 writes EAX in full (name, or "<NONAME>").
// R2: the locals live in one struct with the original's 0x70-byte frame layout ([esp+0xC] .. [esp+0x7B] after its three register pushes): C and D (written by 0x005BB540), Y, lo2 have the
// original's room up to the end of the frame.
// Globals: the 15 bytes of the .data literal "MOVETOCREATION" at 0x00685160 are read through h2::g<uint8_t> (repe cmpsb order, stops at the first difference).
// Unchecked by the lab: the real callees (all mocked).
// Verified in the function lab (tests/lab/ZGROUP_vf000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct ZGROUP_vf000_Frame {          // the original's frame from [esp+0xC] (after `sub esp,0x70; push ebx; push ebp; push esi`)
    uint32_t cur;                    // +0x00  the current link
    uint32_t ptrs[3];                // +0x04  pointer scratch slots (unused here)
    uint32_t lo1[3];                 // +0x10
    uint32_t hi1[3];                 // +0x1C
    uint32_t lo2[3];                 // +0x28
    uint32_t hi2[3];                 // +0x34
    uint32_t C[3];                   // +0x40
    uint32_t D[3];                   // +0x4C
    uint32_t X[3];                   // +0x58
    uint32_t Y[3];                   // +0x64
};
static_assert(sizeof(ZGROUP_vf000_Frame) == 0x70, "frame size");

// mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, no stack arguments; may leave EAX untouched)
__declspec(naked) uint32_t __stdcall ZGROUP_vf000_CallEax0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, one stack argument, RET 4; may leave EAX untouched)
__declspec(naked) uint32_t __stdcall ZGROUP_vf000_CallEax1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
inline uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// dst[i] = (float)(a[i] + b[i])  /  (float)(a[i] - b[i])   (FLD a, FADD/FSUB b, x3, FXCH ST2, FSTP x3: all loads before the stores)
inline void add3(void* dst, const void* a, const void* b) {
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  eax, b
        fld  dword ptr [edx]
        fadd dword ptr [eax]
        fld  dword ptr [edx + 4]
        fadd dword ptr [eax + 4]
        fld  dword ptr [edx + 8]
        fadd dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
inline void sub3(void* dst, const void* a, const void* b) {
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  eax, b
        fld  dword ptr [edx]
        fsub dword ptr [eax]
        fld  dword ptr [edx + 4]
        fsub dword ptr [eax + 4]
        fld  dword ptr [edx + 8]
        fsub dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
// the 15-byte `repe cmpsb` of the name against the .data literal "MOVETOCREATION" (0x00685160): ZF = all 15 equal
inline bool isMoveToCreation(const uint8_t* name) {
    uint32_t lit = 0x00685160u;
    bool zf = true;
    for (uint32_t k = 15; k != 0;) {
        const uint8_t a = *name++;
        const uint8_t b = h2::g<uint8_t>(lit++);
        --k;
        zf = (a == b);
        if (!zf) break;
    }
    return zf;
}
typedef void(__fastcall* MinMaxFn)(void* dst, const void* src);         // 0x005C25D0 / 0x005C2610: ECX = destination, EDX = source, plain RET
} // namespace

uint32_t __fastcall ZGROUP_vf000(void* self, void* /*edx*/) {
    ZGROUP_vf000_Frame f;
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    for (int i = 0; i < 3; ++i) { f.lo1[i] = 0xFE967699u; f.hi1[i] = 0x7E967699u; f.lo2[i] = 0xFE967699u; f.hi2[i] = 0x7E967699u; }
    const uint32_t r9 = ZGROUP_vf000_CallEax0(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x24), bitsOf(self), vt);
    if (r9 == 0u && (h2::rd<uint8_t>(self, 0x14) & 1u) != 0u) {
        f.lo1[0] = 0x451C4000u; f.lo1[1] = 0u; f.lo1[2] = 0x451C4000u;
        f.hi1[0] = 0xC51C4000u; f.hi1[1] = 0u; f.hi1[2] = 0xC51C4000u;
    }
    uint32_t link = h2::rd<uint32_t>(self, 0x50);
    f.cur = link;
    if (link != 0u) {
        const MinMaxFn mn = reinterpret_cast<MinMaxFn>(h2::resolveCall(0x005C25D0));
        const MinMaxFn mx = reinterpret_cast<MinMaxFn>(h2::resolveCall(0x005C2610));
        do {
            void* const L = reinterpret_cast<void*>(static_cast<uintptr_t>(link));
            if ((h2::callThis<uint32_t>(0x005BBCA0, L) & 0xFFu) == 0u) {
                const uint32_t name = h2::callThis<uint32_t>(0x005BDED0, L);
                if (!isMoveToCreation(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(name)))) {
                    if ((h2::callThis<uint32_t>(0x005BB540, L, bitsOf(f.D), bitsOf(f.C)) & 0xFFu) != 0u) {
                        add3(f.X, f.D, f.C);
                        sub3(f.Y, f.D, f.C);
                        mn(f.lo1, f.X);
                        mx(f.hi1, f.Y);
                        mn(f.lo2, f.X);
                        mx(f.hi2, f.Y);
                        link = f.cur;
                    }
                }
            }
            link = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(link)), 0x60);
            f.cur = link;
        } while (link != 0u);
    }
    ZGROUP_vf000_Frame* const fp = &f;
    uint32_t notSentinel;
    __asm {
        mov   edx, fp
        fld   dword ptr [edx + 0x10]
        fcomp dword ptr ds:[641A58h]
        fnstsw ax
        mov   notSentinel, 1
        test  ah, 44h
        jp    L_ne1
        mov   notSentinel, 0
    L_ne1:
    }
    uint32_t r;
    if (notSentinel == 0u) {
        h2::callThis<uint32_t>(0x005BBCE0, h2::rdp(self, 8), 0u, 0u, 0u);
        void* const g = h2::rdp(self, 8);
        f.Y[0] = 0u; f.Y[1] = 0u; f.Y[2] = 0u;
        h2::callThis<uint32_t>(0x005BA9B0, g, bitsOf(f.Y));
        r = 0u;
    } else {
        add3(f.C, f.lo1, f.hi1);
        h2::callThis<uint32_t>(0x005C1EF0, f.C, 0x3F000000u);
        h2::callThis<uint32_t>(0x005BBD00, h2::rdp(self, 8), bitsOf(f.C));
        sub3(f.C, f.lo1, f.C);
        h2::callThis<uint32_t>(0x005BA9B0, h2::rdp(self, 8), bitsOf(f.C));
        __asm {
            mov   edx, fp
            fld   dword ptr [edx + 0x48]
            fmul  dword ptr [edx + 0x48]
            fld   dword ptr [edx + 0x44]
            fmul  dword ptr [edx + 0x44]
            faddp st(1), st(0)
            fld   dword ptr [edx + 0x40]
            fmul  dword ptr [edx + 0x40]
            faddp st(1), st(0)
            fsqrt
            fadd  dword ptr ds:[63B7E8h]
            fstp  dword ptr [r]
        }
    }
    const uint32_t e = h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 8), r);
    uint32_t sw, notSentinel2;
    __asm {
        mov   edx, fp
        fld   dword ptr [edx + 0x28]
        fcomp dword ptr ds:[641A58h]
        fnstsw ax
        mov   sw, eax
        mov   notSentinel2, 1
        test  ah, 44h
        jp    L_ne2
        mov   notSentinel2, 0
    L_ne2:
    }
    if (notSentinel2 == 0u) {
        for (int off = 0x18; off <= 0x2C; off += 4) h2::wr<uint32_t>(self, off, 0u);
        return (e & 0xFFFF0000u) | (sw & 0xFFFFu);
    }
    uint8_t* const me = static_cast<uint8_t*>(self);
    add3(me + 0x24, f.lo2, f.hi2);
    const uint32_t eax = ZGROUP_vf000_CallEax1(static_cast<uint32_t>(h2::resolveCall(0x005C1EF0)), bitsOf(me + 0x24), bitsOf(f.lo2), 0x3F000000u);
    sub3(me + 0x18, f.lo2, me + 0x24);
    return eax;
}

} // namespace h2::impl
