// FUN_005c39d0 -- 0x005C39D0 -- 2x2 matrix * vec2 in place: a TRUE REGISTER convention, ECX = vec2 {x,y} (read and written), EDX = 2x2 matrix {a,b,c,d} (4 floats).
//
//   void __fastcall FUN_005c39d0(float* v /*ECX*/, const float* m /*EDX*/);        // plain RET, no stack argument (single caller: Draw 0x00448E33)
//
//   x = v[0] ; y = v[1] ;
//   v[0] = x * m[0] + y * m[1] ;                         // FADDP of  y*m[1]  and  x*m[0]  (FMUL m32 operand order as in the original)
//   v[1] = y * m[3] + x * m[2] ;                         // stored AFTER v[0] (v[0] is already written, v/m may overlap: the matrix words are read in this order: m[1], m[0], m[3], m[2])
//
// The instruction sequence is the original's (FLD / FLD ST0 / FMUL / FLD ST2 / FMUL / FADDP / FSTP / FMUL / FXCH / FMUL / FADDP / FSTP): the products and sums stay at the live x87 precision until the stores.
// EAX: never written; ECX and EDX are both inputs so `entryEax` is impossible: `void` (the single caller does not read EAX). x87 stack balanced.
// Verified in the function lab (tests/lab/FUN_005c39d0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall FUN_005c39d0(void* v, const void* m) {
    __asm {
        mov   ecx, v
        mov   edx, m
        fld   dword ptr [ecx]
        fld   dword ptr [ecx + 4]
        fld   st(0)
        fmul  dword ptr [edx + 4]
        fld   st(2)
        fmul  dword ptr [edx]
        faddp st(1), st
        fstp  dword ptr [ecx]
        fmul  dword ptr [edx + 0Ch]
        fxch  st(1)
        fmul  dword ptr [edx + 8]
        faddp st(1), st
        fstp  dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
