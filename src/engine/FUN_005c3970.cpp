// FUN_005c3970 -- 0x005C3970 -- sine and cosine of an angle: FSINCOS, sin stored through ECX, cos through EDX. A TRUE REGISTER convention: ECX = sin output pointer, EDX = cos output pointer, the angle on the stack.
//
//   void __fastcall FUN_005c3970(float* sinOut /*ECX*/, float* cosOut /*EDX*/, float angle);     // RET 4 (caller FUN_005C3870 0x005C388C: `lea edx,[..] ; lea ecx,[..] ; push angle ; call`)
//
//   FLD angle ; FSINCOS ; FSTP [EDX] (cos) ; FSTP [ECX] (sin) ; ret 4                // the instructions are the original's (x87 result at the live precision, rounded to float by the stores)
//
// EAX: never written; ECX and EDX are both inputs so `entryEax` is impossible: `void` (the single caller does not read EAX). The lab drives |angle| < 2^63 (FSINCOS leaves the stack unchanged
// out of range, and the second FSTP would then pop an empty register).
// Verified in the function lab (tests/lab/FUN_005c3970.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall FUN_005c3970(void* sinOut, void* cosOut, float angle) {
    __asm {
        fld    angle
        fsincos
        mov    edx, cosOut
        fstp   dword ptr [edx]
        mov    ecx, sinOut
        fstp   dword ptr [ecx]
    }
}

} // namespace h2::impl
