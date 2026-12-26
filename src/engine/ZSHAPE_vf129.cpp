// ZSHAPE vtable slot 129 -- 0x0044F840 -- find the parameter t in [0,1] (stepped by dt) whose point on the shape is closest to a given point.
//
//   float __thiscall ZSHAPE_vf129(ZSHAPE* this, uint32_t unused, const float* point, float dt);   // RET 12; result in ST0 (a float)
//
// cur = -dt;  bestT = 0.0f;  bestD = 1.0e38f (0x7E967699, stored in the first stack argument's slot: that argument is never read);  buf = 12-byte vector
// if (cur < 1.0) do {                               // a NaN or cur >= 1.0 skips the loop
//     cur = (float)(cur + dt);   if (cur_before_rounding > 1.0) cur = 1.0f;     // the clamp tests the UNROUNDED sum (x87), the stored float is rounded
//     this.vf138(&buf, cur);                        // slot 0x228/4 = 138: point on the shape at t (hidden result buffer, then the float as a raw dword)
//     this.vf034(&buf);                             // slot 0x88/4  = 34 : in-place conversion of the vector
//     d = f_0x005C1E70(ecx = &buf, edx = point);    // custom register convention, the (squared) distance comes back in ST0
//     if (d < bestD) { bestD = (float)d; bestT = cur; }      // x87 compare of ST0 against the float; unordered / equal / greater do nothing
// } while (cur < 1.0);                               // compared as a double 1.0 constant (0x0063C060); NaN ends the loop
// return bestT;                                     // `fld [bestT]` -> ST0
//
// x87: every arithmetic step and compare is executed with the same instructions in __asm blocks, so the result is identical at any precision-control
// setting of the live FPU (the game's main thread runs 24-bit). The compare outcomes are decoded from FNSTSW exactly as the original's `test ah,N ; jp/jnz` do.
// The 12-byte buffer is the original's whole result area (locals sit below it: cur at -0x14, bestT at -0x10).
// Verified in the function lab (tests/lab/ZSHAPE_vf129.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZSHAPE_vf129(void* self, void* /*edx*/, uint32_t /*unusedArg1*/, const void* point, uint32_t dtBits) {
    uint32_t cur = 0;                                  // [esp+4] of the original: the current t (a float stored by FST / FSTP)
    uint32_t bestT = 0u;                               // [esp+8]: the best t so far (0.0f)
    uint32_t buf[3];                                   // the 12-byte vector the vf138 / vf034 callees fill in
    uint32_t bestD = 0x7E967699u;                      // 1.0e38f
    uint32_t sw = 0;
    uint32_t improved = 0;
    const double kOneD = 1.0;                          // [0x0063C060]
    const float kOne = 1.0f;                           // [0x0063B7E8]
    const uintptr_t distFn = h2::resolveCall(0x005C1E70);
    const void* const bufp = &buf[0];
    buf[0] = buf[1] = buf[2] = 0u;

    __asm {
        fld   dword ptr [dtBits]
        fchs
        fstp  dword ptr [cur]
        fld   dword ptr [cur]
        fcomp qword ptr [kOneD]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    {
        const unsigned v = (sw >> 8) & 5u;             // test ah,5 ; jp -> done  (PF set for 0 and 5)
        if (v == 0u || v == 5u) goto done;
    }
    for (;;) {
        __asm {
            fld   dword ptr [cur]
            fadd  dword ptr [dtBits]
            fst   dword ptr [cur]
            fcomp dword ptr [kOne]
            fnstsw ax
            movzx eax, ax
            mov   sw, eax
        }
        if (((sw >> 8) & 0x41u) == 0u) cur = 0x3F800000u;      // test ah,0x41 ; jnz skip -> sum greater than 1.0: clamp
        h2::vcall<uint32_t>(self, 138, &buf[0], cur);
        h2::vcall<uint32_t>(self, 34, &buf[0]);
        __asm {
            mov   ecx, bufp
            mov   edx, point
            call  dword ptr [distFn]
            fcom  dword ptr [bestD]
            fnstsw ax
            test  ah, 5
            jp    skip
            fstp  dword ptr [bestD]
            mov   improved, 1
            jmp   fin
        skip:
            fstp  st(0)
            mov   improved, 0
        fin:
        }
        if (improved) bestT = cur;
        __asm {
            fld   dword ptr [cur]
            fcomp qword ptr [kOneD]
            fnstsw ax
            movzx eax, ax
            mov   sw, eax
        }
        const unsigned v = (sw >> 8) & 5u;             // jnp -> loop again (PF clear for 1 and 4)
        if (!(v == 1u || v == 4u)) break;
    }
done:
    float r;
    std::memcpy(&r, &bestT, sizeof r);
    return r;
}

} // namespace h2::impl
