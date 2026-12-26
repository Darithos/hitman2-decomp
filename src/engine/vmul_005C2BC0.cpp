// vmul_005C2BC0 -- 0x005C2BC0 -- 3D float vector component product: dst = a * b (three floats), the x87 way.
//
//   void* __fastcall vmul_005C2BC0(void* dst /*ECX*/, const void* a /*EDX*/, const void* b);    // register convention: ECX and EDX are inputs, ONE stack argument (RET 4)
//
//   dst[i] = a[i] * b[i]   for i = 0..2                // each `fld [a+4i]; fmul [b+4i]; fstp [dst+4i]` on the live FPU: one rounding to float, NaN rules of the x87
//   return b;                                          // EAX = b (`mov eax,[esp+4]`, never overwritten: all of EAX)
//
// The body is the original's instruction sequence in an __asm block (exact x87 result, NaN payloads and load/store order; dst may overlap a / b).
// Callers (0x00610CBC, ...): `push b; mov edx,a; lea ecx,dst; call`; the 0x00610CBC one does not read EAX (a later `xor eax,eax`).
// Verified in the function lab (tests/lab/vmul_005C2BC0.cpp). Not hooked into the game.
#include <cstdint>

#pragma warning(disable : 4035)   // the result is left in EAX by the asm block

namespace h2::impl {

void* __fastcall vmul_005C2BC0(void* /*dst*/, const void* /*a*/, const void* b) {
    __asm {
        fld   dword ptr [edx]
        mov   eax, b
        fmul  dword ptr [eax]
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fmul  dword ptr [eax + 4]
        fstp  dword ptr [ecx + 4]
        fld   dword ptr [edx + 8]
        fmul  dword ptr [eax + 8]
        fstp  dword ptr [ecx + 8]
    }
}

} // namespace h2::impl
