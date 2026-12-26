// ZLightOverlay vtable slot 55 -- 0x0047B150 -- light-overlay update: when the position's z (a4[2]) is not below 5.0 and 0x0047B080 gives an intensity, cast 8 probe rays
// around the object (rotating 45 degrees each time) through the collision object g_pSysInterface->0x18A0->0x1C (slot 12), turn the number of hits into an alpha
// value, and for each of the 6 overlay sprites (this+0x28 + 12*j with a non-zero +0x30 component, sprite objects at this+0x70 + 4*j) place it, colour it and hand it to
// a1->vf97.
//
//   uint32_t __thiscall ZLightOverlay_vf055(ZLightOverlay* this, ZObj* a1, ZGeom* a2, uint32_t a3 /*unused*/, const float* a4);   // RET 0x10
//
// The original's frame (`sub esp,0xfc`) is emulated as one byte array F with the same offsets (F+x = the original's [esp+x] after its three register pushes), so every
// pointer handed to a callee has the room it has in the original:
//   if (!(a4[2] < 5.0f)) ... else return (entryEax & 0xFFFF0000) | x87 status word;      // FLD; FCOMP [0x63FEE0]; FNSTSW AX; TEST AH,5; JNP ret (only AX is written)
//   r = 0x0047B080(this, a2, a4); if (!r) return 0;  F80 = r;
//   0x005C2BE0(F+9C) (3x3 init); a2->vf152(F+18, a4);
//   F58 = a4[2] (FST); F2C..F34 = (0, 0, 5.0); F50 = F54 = 0; if (a4[2] > a2->0x64) F58 = a2->0x64 (raw);
//   a2->vf153(F+50, F+18); F3C = this->0x18 * 0.1f (FSTP); F38 = F40 = F44..F4C = F5C..F64 = F68..F70 = F74 = F78 = 0; F7C = pi/4;
//   a2->vf34(F+44); this->vf34(F+5C);
//   8 times: F20..F28 = F38..F40; a2->vf35(F+20); F20 += F5C; F20 -= F44; FC0 = 1.0f;
//            if (g_pSysInterface->0x18A0->0x1C->vf12(F+C0, 0, F+44, F+20, 1, -1, 1, 1) & 0xFF) ++hits;   // the global is re-read every time
//            0x005C36B0(ECX = F+38, EDX = F+74);                                            // rotate the probe vector
//   alpha = __ftol((1.0f - (int64)hits * 0.125f) * (int)r); color = (alpha << 24) | 0xFFFFFF;    // FILD qword; FMUL; FSUBR; FIMUL; call 0x005A145C
//   for j in 0..5: e = this + 0x28 + 12*j; if (e[2] == 0.0f) continue;                     // FCOMP [0x63B7F0]; TEST AH,0x44; JNP skip
//     F10 = e[2] (raw); F14 = -e[2] (FLD; FCHS; FSTP); a2->vf153(F+2C, F+10);
//     spr = this->(0x70 + 4j); spr->4->0xC = F2C; s = 1.0f - e[1];                          // the store happens before the FSUB reads e[1]
//     F10 = F18; F14 = F1C; 0x005C3B40(F+10, s); a2->vf153(F+2C, F+10);
//     this->(0x70 + 4j)->4->0x14 = color; a1->vf97(e[0], F+9C, F+2C, F+68, 0x7E967699, this->(0x70 + 4j));
//   return 0;
//
// EAX AT THE RETs: (entryEax & 0xFFFF0000) | the LIVE x87 status word after the first FCOMP (the same FLD / FCOMP / FNSTSW run in __asm here); 0 when 0x0047B080 returns 0;
// 0 at the end (the loop counter). No callee result reaches EAX. All x87 sequences are the original's instructions in __asm (exact at every precision control).
// Verified in the function lab (tests/lab/ZLightOverlay_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// FLD a4[2]; FCOMP [5.0f]; FNSTSW AX -> the status word.
uint32_t CmpZ(const void* a4, const void* k) {
    uint32_t sw;
    __asm {
        mov   ecx, a4
        mov   edx, k
        fld   dword ptr [ecx + 8]
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
// FLD [src]; FST [dst]; FCOMP [other]; FNSTSW AX; TEST AH,0x41 -> 1 when src > other (ordered).
uint32_t StoreGt(const void* src, void* dst, const void* other) {
    uint32_t r;
    __asm {
        mov   ecx, src
        mov   edx, dst
        fld   dword ptr [ecx]
        fst   dword ptr [edx]
        mov   ecx, other
        fcomp dword ptr [ecx]
        fnstsw ax
        xor   ecx, ecx
        test  ah, 41h
        jnz   ng1
        inc   ecx
    ng1:
        mov   r, ecx
    }
    return r;
}
// *dst = (float)(*a * *b)  (FLD; FMUL; FSTP)
void MulStore(const void* a, const void* b, void* dst) {
    __asm {
        mov  ecx, a
        mov  edx, b
        fld  dword ptr [ecx]
        fmul dword ptr [edx]
        mov  ecx, dst
        fstp dword ptr [ecx]
    }
}
// v += w (FLD [v]; FADD [w] x3; FXCH ST2; FSTP x3)
void AddIn(void* v, const void* w) {
    __asm {
        mov  ecx, v
        mov  edx, w
        fld  dword ptr [ecx]
        fadd dword ptr [edx]
        fld  dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fld  dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
// v -= w
void SubIn(void* v, const void* w) {
    __asm {
        mov  ecx, v
        mov  edx, w
        fld  dword ptr [ecx]
        fsub dword ptr [edx]
        fld  dword ptr [ecx + 4]
        fsub dword ptr [edx + 4]
        fld  dword ptr [ecx + 8]
        fsub dword ptr [edx + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
// __ftol((*one - (double)(int64)hits * *eighth) * (int)*r): FILD qword; FMUL; FSUBR; FIMUL dword; call 0x005A145C.
uint32_t Alpha(const void* hits64, const void* eighth, const void* one, const void* r) {
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    uint32_t a;
    __asm {
        mov   ecx, hits64
        fild  qword ptr [ecx]
        mov   ecx, eighth
        fmul  dword ptr [ecx]
        mov   ecx, one
        fsubr dword ptr [ecx]
        mov   ecx, r
        fimul dword ptr [ecx]
        call  dword ptr [ftol]
        mov   a, eax
    }
    return a;
}
// 1 when *p == *z (FCOMP; TEST AH,0x44; JNP).
uint32_t EqF(const void* p, const void* z) {
    uint32_t r;
    __asm {
        mov   ecx, p
        mov   edx, z
        fld   dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        xor   ecx, ecx
        test  ah, 44h
        jp    ne1
        inc   ecx
    ne1:
        mov   r, ecx
    }
    return r;
}
// *dst = -*src (FLD; FCHS; FSTP)
void NegStore(const void* src, void* dst) {
    __asm {
        mov  ecx, src
        mov  edx, dst
        fld  dword ptr [ecx]
        fchs
        fstp dword ptr [edx]
    }
}
// returns the bits of (float)(*one - *x) (FLD; FSUB; FSTP)
uint32_t OneMinus(const void* one, const void* x) {
    uint32_t r;
    __asm {
        mov  ecx, one
        mov  edx, x
        fld  dword ptr [ecx]
        fsub dword ptr [edx]
        fstp dword ptr [r]
    }
    return r;
}
inline void Put(uint8_t* f, uint32_t off, uint32_t v) { std::memcpy(f + off, &v, 4); }
inline uint32_t Get(const uint8_t* f, uint32_t off) { uint32_t v; std::memcpy(&v, f + off, 4); return v; }
} // namespace

uint32_t __fastcall ZLightOverlay_vf055(void* self, uint32_t entryEax, void* a1, void* a2, uint32_t /*a3*/, const float* a4) {
    const uint32_t sw = CmpZ(a4, h2::gaddr(0x0063FEE0));
    const uint32_t cc = (sw >> 8) & 0x5u;                     // test ah,5 ; jnp: exactly one of C0 / C2 = below
    if (cc == 0x1u || cc == 0x4u) return (entryEax & 0xFFFF0000u) | (sw & 0xFFFFu);
    uint8_t* const b = static_cast<uint8_t*>(self);
    alignas(8) uint8_t F[0x108];
    const uint32_t r = h2::callThis<uint32_t>(0x0047B080, self, a2, a4);
    if (r == 0u) return 0u;
    Put(F, 0x80, r);
    h2::callThis<uint32_t>(0x005C2BE0, F + 0x9C);
    h2::vcall<uint32_t>(a2, 152, F + 0x18, a4);
    const uint32_t gt = StoreGt(reinterpret_cast<const uint8_t*>(a4) + 8, F + 0x58, static_cast<const uint8_t*>(a2) + 0x64);
    Put(F, 0x2C, 0u);
    Put(F, 0x30, 0u);
    Put(F, 0x34, 0x40A00000u);
    Put(F, 0x50, 0u);
    Put(F, 0x54, 0u);
    if (gt) Put(F, 0x58, rd<uint32_t>(a2, 0x64));
    h2::vcall<uint32_t>(a2, 153, F + 0x50, F + 0x18);
    MulStore(b + 0x18, h2::gaddr(0x0063F4BC), F + 0x3C);
    Put(F, 0x68, 0u);
    Put(F, 0x6C, 0u);
    Put(F, 0x70, 0u);
    Put(F, 0x44, 0u);
    Put(F, 0x48, 0u);
    Put(F, 0x4C, 0u);
    Put(F, 0x5C, 0u);
    Put(F, 0x60, 0u);
    Put(F, 0x64, 0u);
    Put(F, 0x38, 0u);
    Put(F, 0x40, 0u);
    Put(F, 0x74, 0u);
    Put(F, 0x78, 0u);
    Put(F, 0x7C, 0x3F490FDBu);
    h2::vcall<uint32_t>(a2, 34, F + 0x44);
    h2::vcall<uint32_t>(self, 34, F + 0x5C);
    uint32_t hits = 0u;
    typedef void(__fastcall * Rot)(void*, void*);
    const Rot rot = reinterpret_cast<Rot>(h2::resolveCall(0x005C36B0));
    for (uint32_t cnt = 8u; cnt != 0u; --cnt) {
        Put(F, 0x24, Get(F, 0x3C));
        Put(F, 0x20, Get(F, 0x38));
        Put(F, 0x28, Get(F, 0x40));
        h2::vcall<uint32_t>(a2, 35, F + 0x20);
        AddIn(F + 0x20, F + 0x5C);
        SubIn(F + 0x20, F + 0x44);
        void* const coll = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x1C);
        Put(F, 0xC0, 0x3F800000u);
        if ((h2::vcall<uint32_t>(coll, 12, F + 0xC0, 0u, F + 0x44, F + 0x20, 1u, 0xFFFFFFFFu, 1u, 1u) & 0xFFu) != 0u) ++hits;
        rot(F + 0x38, F + 0x74);
    }
    Put(F, 0x88, hits);
    Put(F, 0x8C, 0u);
    Put(F, 0x80, r);
    Put(F, 0x84, 0u);
    const uint32_t alpha = Alpha(F + 0x88, h2::gaddr(0x00640834), h2::gaddr(0x0063B7E8), F + 0x80);
    const uint32_t color = (alpha << 24) | 0xFFFFFFu;
    for (uint32_t j = 0; j < 6u; ++j) {
        uint8_t* const e = b + 0x28 + 12u * j;                 // EDI = e + 8
        uint8_t* const spr = b + 0x70 + 4u * j;                // EBX
        if (EqF(e + 8, h2::gaddr(0x0063B7F0))) continue;
        Put(F, 0x10, rd<uint32_t>(e, 8));
        NegStore(e + 8, F + 0x14);
        h2::vcall<uint32_t>(a2, 153, F + 0x2C, F + 0x10);
        wr<uint32_t>(rdp(rdp(spr, 0), 4), 0xC, Get(F, 0x2C));
        const uint32_t s = OneMinus(h2::gaddr(0x0063B7E8), e + 4);
        const uint32_t v1c = Get(F, 0x1C);
        const uint32_t v18 = Get(F, 0x18);
        Put(F, 0x14, v1c);
        Put(F, 0x10, v18);
        h2::callThis<uint32_t>(0x005C3B40, F + 0x10, s);
        h2::vcall<uint32_t>(a2, 153, F + 0x2C, F + 0x10);
        wr<uint32_t>(rdp(rdp(spr, 0), 4), 0x14, color);
        void* const o = rdp(spr, 0);
        h2::vcall<uint32_t>(a1, 97, rd<uint32_t>(e, 0), F + 0x9C, F + 0x2C, F + 0x68, 0x7E967699u, o);
    }
    return 0u;
}

} // namespace h2::impl
