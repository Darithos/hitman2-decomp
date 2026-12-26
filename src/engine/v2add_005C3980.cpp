// v2add_005C3980 -- 0x005C3980 -- 2D float vector sum: dst = a + b (two floats), the x87 way.
//
//   void* __fastcall v2add_005C3980(void* dst /*ECX*/, const void* a /*EDX*/, const void* b);    // register convention: ECX and EDX are inputs, ONE stack argument (RET 4)
//
//   dst[0] = a[0] + b[0];  dst[1] = a[1] + b[1];       // each `fld [a+i]; fadd [b+i]; fstp [dst+i]` on the live FPU (24-bit PC in the game): one rounding to float, NaN rules of the x87
//   return b;                                          // EAX = b (`mov eax,[esp+4]`, never overwritten: all of EAX)
//
// The body is the original's instruction sequence in an __asm block so the x87 result, the NaN payloads and the load/store order (dst may overlap a / b) are exactly the original's.
// The caller (0x004BA314: `push b; mov edx,a; lea ecx,dst; call`) does not read EAX; it is returned anyway. ECX/EDX are inputs; this function keeps them (the hook stub restores them too).
// Verified in the function lab (tests/lab/v2add_005C3980.cpp). Not hooked into the game.
#include <cstdint>

#pragma warning(disable : 4035)   // the result is left in EAX by the asm block

namespace h2::impl {

void* __fastcall v2add_005C3980(void* /*dst*/, const void* /*a*/, const void* b) {
    __asm {
        fld   dword ptr [edx]
        mov   eax, b
        fadd  dword ptr [eax]
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fadd  dword ptr [eax + 4]
        fstp  dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
