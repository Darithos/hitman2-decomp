// ZPICOBJ vtable slot 132 -- 0x0044B780 -- bilinear sample of a picture at a texture coordinate: fetches the picture data (mip a2+1) from the object at this+0x33,
// turns the uv into a texel position and blends the four neighbouring texels with slot 131 (a lerp of two packed colours); for 8-bit pictures (this[0x2F] <= 0xFF)
// the texel indices come from slot 133 and a palette, and an optional second palette lookup (palette + 0x30, index >> 2) goes to a3.
//
//   uint32_t __thiscall ZPICOBJ_vf132(ZPICOBJ* this, const float* a1 /*uv*/, int a2, uint32_t* a3 /*optional out[2]*/);   RET 0xC
//
//   t = [this+0x33]->vf12(a2 + 1);  w = (short)t[0];  h = (short)t[2];
//   fx = (float)(w * a1[0]); fy = (float)(h * a1[1]);   ix = __ftol(fx); iy = __ftol(fy);         (x87: FILD/FMUL/FSTP m32, then the game's own __ftol 0x5A145C)
//   if (ix >= w || iy >= h || ix < 0 || iy < 0) return 0;                                       (signed)
//   fx -= ix; fy -= iy;  if (ix + 1 >= w) ix = w - 2;  if (iy + 1 >= h) iy = h - 2;
//   if ((int)this[0x2F] > 0xFF) {                                                               (32-bit texels)
//       if (a3) { f = g[0x6A8C88]; if (f) f() (EAX = f, ECX = h or h-2, EDX = old ix + 1 as in the original) else INT3; }
//       w = (short)t[0] (re-read);  p = t + 4 + 4*(w*iy + ix);
//       return vf131(vf131(p[0], p[1], fx), vf131(p[w], p[w+1], fx), fy);
//   }
//   pal = [this+0x33]->vf12(0);  c3 = w; c2 = h (the original's a2/a1 slots, low byte used);  this->vf133(t + 4, ix, iy, (short)t[0], &c3, &c2, &c0, &c1);
//   r = vf131(vf131(pal[c3], pal[c2], fx), vf131(pal[c0], pal[c1], fx), fy);
//   if (a3) { a3[0] = r; q = pal + 0x30; a3[1] = vf131(vf131(q[c3>>2], q[c2>>2], fx), vf131(q[c0>>2], q[c1>>2], fx), fy); }
//   return r;
//
// EAX AT THE RET: 0 (`xor eax,eax`) on the four range exits, else the result of the last / third slot-131 call. Slot 131 of ZPICOBJ (the only class holding this
// slot-132 method; no subclasses in data/vtables_raw.json) is 0x0044B5D0, which ends in `or eax,ecx` (full EAX on its only path): no EAX preload needed.
// __ftol (0x5A145C) writes EAX/EDX on its only path. Slot 133 = 0x0044B6B0 writes exactly one byte through each of its 4 pointers (all paths).
// Locals: a 0x14-byte array laid out like the original's frame E+0x10..E+0x24 (c0 +2, c1 +3, fx +4, fy +8, iy +0xC, ix +0x10); c2/c3 are dwords (the original uses
// its own a1/a2 argument slots, which hold h/w at that point).
// The INT3 path (null handler, a3 != 0) is reproduced with __debugbreak() and continues like the original does after the breakpoint.
// Verified in the function lab (tests/lab/ZPICOBJ_vf132.cpp).
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = frame, EDX = a1, [esp+4] = &{w, h}: fx = w * a1[0], fy = h * a1[1] (FILD / FMUL m32 / FSTP m32)
__declspec(naked) void __fastcall P132_Mul(void* /*fr*/, const void* /*a1*/, const int* /*wh*/) {
    __asm {
        mov  eax, [esp + 4]
        fild dword ptr [eax]
        fmul dword ptr [edx]
        fstp dword ptr [ecx + 4]
        fild dword ptr [eax + 4]
        fmul dword ptr [edx + 4]
        fstp dword ptr [ecx + 8]
        ret  4
    }
}
// ECX = &float, EDX = __ftol (resolved): returns __ftol(*p)
__declspec(naked) int __fastcall P132_Ftol(const void* /*p*/, uintptr_t /*fn*/) {
    __asm {
        fld  dword ptr [ecx]
        jmp  edx
    }
}
// ECX = frame: fx = fx - ix, fy = fy - iy  (FILD m32; FSUBR m32; FSTP m32)
__declspec(naked) void __fastcall P132_Frac(void* /*fr*/) {
    __asm {
        fild  dword ptr [ecx + 10h]
        fsubr dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 4]
        fild  dword ptr [ecx + 0Ch]
        fsubr dword ptr [ecx + 8]
        fstp  dword ptr [ecx + 8]
        ret
    }
}
// call fn with EAX = fn, ECX = ecxVal, EDX = edxVal (the registers the original has at `call eax`)
__declspec(naked) void __fastcall P132_CallHandler(uint32_t /*ecxVal*/, uint32_t /*edxVal*/, uint32_t /*fn*/) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZPICOBJ_vf132(void* self, void* /*edx*/, const void* a1, uint32_t a2, void* a3) {
    using h2::rd;
    using h2::vcall;
    uint32_t fr32[5];                                    // E+0x10 .. E+0x24
    uint8_t* const fr = reinterpret_cast<uint8_t*>(fr32);
    const uint8_t* const t = static_cast<const uint8_t*>(vcall<void*>(h2::rdp(self, 0x33), 12, a2 + 1u));
    int wh[2];
    wh[0] = rd<int16_t>(t, 0);
    wh[1] = rd<int16_t>(t, 2);
    const int w = wh[0], h = wh[1];
    P132_Mul(fr, a1, wh);
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    int ix = P132_Ftol(fr + 4, ftol);
    fr32[4] = static_cast<uint32_t>(ix);
    int iy = P132_Ftol(fr + 8, ftol);
    fr32[3] = static_cast<uint32_t>(iy);
    if (ix >= w) return 0u;
    if (iy >= h) return 0u;
    if (ix < 0) return 0u;
    if (iy < 0) return 0u;
    const int ixOld = ix;
    P132_Frac(fr);
    if (ix + 1 >= w) ix = w - 2;
    int hReg = h;
    if (iy + 1 >= h) { hReg = h - 2; fr32[3] = static_cast<uint32_t>(hReg); iy = hReg; }
    const uint32_t fx = fr32[1];
    if (rd<int32_t>(self, 0x2F) > 0xFF) {
        if (a3 != nullptr) {
            const uint32_t f = h2::g<uint32_t>(0x006A8C88);
            if (f != 0u) P132_CallHandler(static_cast<uint32_t>(hReg), static_cast<uint32_t>(ixOld + 1), f);
            else __debugbreak();
        }
        const uint32_t w2 = static_cast<uint32_t>(static_cast<int32_t>(rd<int16_t>(t, 0)));
        const uint32_t idx = w2 * static_cast<uint32_t>(iy) + static_cast<uint32_t>(ix);
        const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t)) + idx * 4u + 4u;
        const void* const pb = reinterpret_cast<const void*>(static_cast<uintptr_t>(base));
        const void* const pw = reinterpret_cast<const void*>(static_cast<uintptr_t>(base + w2 * 4u));
        const uint32_t p10 = rd<uint32_t>(pb, 4);
        const uint32_t p01 = rd<uint32_t>(pw, 0);
        const uint32_t p11 = rd<uint32_t>(pw, 4);
        const uint32_t p00 = rd<uint32_t>(pb, 0);
        const uint32_t r1 = vcall<uint32_t>(self, 131, p00, p10, fx);
        const uint32_t r2 = vcall<uint32_t>(self, 131, p01, p11, fr32[1]);
        return vcall<uint32_t>(self, 131, r1, r2, fr32[2]);
    }
    const uint8_t* const pal = static_cast<const uint8_t*>(vcall<void*>(h2::rdp(self, 0x33), 12, 0u));
    uint32_t c3 = static_cast<uint32_t>(w), c2 = static_cast<uint32_t>(h);
    vcall<uint32_t>(self, 133, t + 4, static_cast<uint32_t>(ix), fr32[3], static_cast<uint32_t>(static_cast<int32_t>(rd<int16_t>(t, 0))), &c3, &c2, fr + 2, fr + 3);
    const uint32_t i0 = fr[2], i1 = fr[3], i2 = c2 & 0xFFu, i3 = c3 & 0xFFu;
    const uint32_t fxv = fr32[1];
    const uint32_t r1 = vcall<uint32_t>(self, 131, rd<uint32_t>(pal, 4 * i3), rd<uint32_t>(pal, 4 * i2), fxv);
    const uint32_t r2 = vcall<uint32_t>(self, 131, rd<uint32_t>(pal, 4 * i0), rd<uint32_t>(pal, 4 * i1), fxv);
    const uint32_t res = vcall<uint32_t>(self, 131, r1, r2, fr32[2]);
    if (a3 != nullptr) {
        h2::wr<uint32_t>(a3, 0, res);
        const uint8_t* const q = pal + 0x30;
        const uint32_t s1 = vcall<uint32_t>(self, 131, rd<uint32_t>(q, 4 * (i3 >> 2)), rd<uint32_t>(q, 4 * (i2 >> 2)), fxv);
        const uint32_t s2 = vcall<uint32_t>(self, 131, rd<uint32_t>(q, 4 * (i0 >> 2)), rd<uint32_t>(q, 4 * (i1 >> 2)), fxv);
        const uint32_t s3 = vcall<uint32_t>(self, 131, s1, s2, fr32[2]);
        h2::wr<uint32_t>(a3, 4, s3);
    }
    return res;
}

} // namespace h2::impl
