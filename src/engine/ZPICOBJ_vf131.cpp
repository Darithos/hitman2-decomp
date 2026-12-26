// ZPICOBJ vtable slot 131 -- 0x0044B5D0 -- [x87] linearly interpolate two packed 0xAARRGGBB colors by t (per channel, truncated), returning the packed result.
//
//   uint32_t __thiscall ZPICOBJ_vf131(ZPICOBJ* this, uint32_t colorA, uint32_t colorB, float t);      // RET 12; EAX = the packed color; `this` is not used
//
// For each channel k (byte 2, byte 3, byte 1, byte 0 of the colors, in this order -- the order of the original's four _ftol calls):
//     a = that byte of colorA, b = that byte of colorB   (both zero-extended)
//     res_k = _ftol( (float)(b - a) * t + a )       // FILD int; FMUL m32 (t); FIADD int; then the CRT _ftol 0x005A145C (ST0 in, EAX = truncated low dword)
// result = res4 | (res3 << 8) | (res1 << 16) | (res2 << 24)            // res1 = byte 2, res2 = byte 3 (top), res3 = byte 1, res4 = byte 0; NOT masked to 8 bits: an out-of-range
//                                                                       // channel (t outside 0..1, NaN, infinity -> 0) bleeds into the neighbouring bits exactly like the original
//
// The x87 work runs in four __asm blocks with the original's own FILD / FMUL m32 / FIADD / call _ftol sequence, so rounding at the LIVE precision control (the game's main thread runs
// 24-bit), NaN / infinity / out-of-int64-range conversions (-> low dword 0) and the sticky status bits are the original's; the real _ftol (0x005A145C, plain call: it restores the
// control word and only clobbers EAX/EDX) runs. The FPU stack is empty on exit. The original keeps the partial color in its (callee-owned) argument slots, here those are locals.
// EAX is the `or eax,ecx` result: a full 32-bit value, no callee-EAX exposure (_ftol writes EAX on its only path).
// Verified in the function lab (tests/lab/ZPICOBJ_vf131.cpp, also at FNLAB_PC=24 / 53 / 64). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_vf131(void* /*self*/, void* /*edx*/, uint32_t colorA, uint32_t colorB, uint32_t tBits) {
    int32_t d1, d2, d3, d4, b1, b2, b3, b4;
    uint32_t r1, r2, r3, r4;
    b1 = static_cast<int32_t>((colorA >> 16) & 0xFFu);
    d1 = static_cast<int32_t>((colorB >> 16) & 0xFFu) - b1;
    __asm {
        fild  dword ptr [d1]
        fmul  dword ptr [tBits]
        fiadd dword ptr [b1]
        mov   edx, 0x005A145C
        call  edx                                  // _ftol
        mov   r1, eax
    }
    b2 = static_cast<int32_t>(colorA >> 24);
    d2 = static_cast<int32_t>(colorB >> 24) - b2;
    __asm {
        fild  dword ptr [d2]
        fmul  dword ptr [tBits]
        fiadd dword ptr [b2]
        mov   edx, 0x005A145C
        call  edx                                  // _ftol
        mov   r2, eax
    }
    b3 = static_cast<int32_t>((colorA >> 8) & 0xFFu);
    d3 = static_cast<int32_t>((colorB >> 8) & 0xFFu) - b3;
    __asm {
        fild  dword ptr [d3]
        fmul  dword ptr [tBits]
        fiadd dword ptr [b3]
        mov   edx, 0x005A145C
        call  edx                                  // _ftol
        mov   r3, eax
    }
    b4 = static_cast<int32_t>(colorA & 0xFFu);
    d4 = static_cast<int32_t>(colorB & 0xFFu) - b4;
    __asm {
        fild  dword ptr [d4]
        fmul  dword ptr [tBits]
        fiadd dword ptr [b4]
        mov   edx, 0x005A145C
        call  edx                                  // _ftol
        mov   r4, eax
    }
    uint32_t acc = r1 | (r2 << 8);
    acc <<= 8;
    acc |= r3;
    acc <<= 8;
    return r4 | acc;
}

} // namespace h2::impl
