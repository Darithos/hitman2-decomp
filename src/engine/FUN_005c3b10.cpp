// FUN_005c3b10 -- 0x005C3B10 -- 2D distance between two points: sqrt((a.x-b.x)^2 + (a.y-b.y)^2). A TRUE REGISTER convention: ECX = a {x,y}, EDX = b {x,y}; the result is a float in ST0.
//
//   float __fastcall FUN_005c3b10(const float* a /*ECX*/, const float* b /*EDX*/);    // plain RET, no stack argument (single caller: FrameUpdate 0x00540286: `lea ecx,[esi+0x2E2] ; mov edx,ebx ; call`); result in ST0
//
//   dx = a[0] - b[0] ; dy = a[1] - b[1] ;                // FLD / FSUB m32 at the live x87 precision
//   t = (float)(dx*dx + dy*dy) ;                          // FSTP m32 into the `push ecx` slot: the sum is ROUNDED TO FLOAT before the call
//   return 0x00412F90(t) ;                                // __stdcall float sqrt (`fld [esp+4] ; fsqrt ; ret 4`, no ECX), result left in ST0 as it is; the original's `ret` follows it
//
// EAX: the function never writes it (0x00412F90 does not either) and the result is the ST0 float, so the return type is float; the single caller reads ST0 only.
// Verified in the function lab (tests/lab/FUN_005c3b10.cpp; 0x00412F90 mocked, its float result compared bitwise). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

float __fastcall FUN_005c3b10(const void* a, const void* b) {
    float t;
    __asm {
        mov   ecx, a
        mov   edx, b
        fld   dword ptr [ecx]
        fsub  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fsub  dword ptr [edx + 4]
        fld   st(0)
        fmul  st(0), st(1)
        fld   st(2)
        fmul  st(0), st(3)
        faddp st(1), st
        fstp  dword ptr [t]
        fstp  st(0)
        fstp  st(0)
    }
    return h2::callStd<float>(0x00412F90, t);
}

} // namespace h2::impl
