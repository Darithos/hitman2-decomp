// v2sub -- 0x005C3B70 -- 2D float vector difference: dst = a - b (two floats), the x87 way.
//
//   void* __fastcall v2sub(void* dst /*ECX*/, const void* a /*EDX*/, const void* b);    // register convention: ECX and EDX are inputs, ONE stack argument (RET 4)
//
//   dst[0] = a[0] - b[0];  dst[1] = a[1] - b[1];       // each `fld [a+i]; fsub [b+i]; fstp [dst+i]` on the live FPU: one rounding to float, NaN rules of the x87
//   return b;                                          // EAX = b (`mov eax,[esp+4]`, never overwritten: all of EAX)
//
// The body is the original's instruction sequence in an __asm block (exact x87 result, NaN payloads and load/store order; dst may overlap a / b).
// Callers (0x0049A569, 0x004BFFAE ...): `push b; mov edx,a; lea ecx,dst; call`; none checked reads EAX after the call.
// Verified in the function lab (tests/lab/v2sub.cpp). Not hooked into the game.
#include <cstdint>

#pragma warning(disable : 4035)   // the result is left in EAX by the asm block

namespace h2::impl {

void* __fastcall v2sub(void* /*dst*/, const void* /*a*/, const void* b) {
    __asm {
        fld   dword ptr [edx]
        mov   eax, b
        fsub  dword ptr [eax]
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fsub  dword ptr [eax + 4]
        fstp  dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
