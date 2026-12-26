// v2mmul -- 0x005C39B0 -- 2D vector times a 2x2 matrix (m laid out as m0 m1 / m2 m3), the x87 way, written back in place.
//
//   void __fastcall v2mmul(void* v /*ECX*/, const void* m /*EDX*/);    // register convention: ECX and EDX are inputs, no stack argument, plain RET
//
//   x = v[0]; y = v[1];
//   v[0] = y * m[2] + x * m[0];                        // fld v[1]; fmul m[2]; fld x; fmul m[0]; faddp; fstp v[0]   (the sum is formed as (y*m2) + (x*m0))
//   v[1] = y * m[3] + x * m[1];                        // fmul m[3] on y, fmul m[1] on x, faddp, fstp v[1]
//
// Both products and the sum stay in the FPU at the live precision control and are rounded once to float at each store. `v` is read before it is written (x, y live in ST registers).
// The original never writes EAX (callers: `mov edx,ebx; lea ecx,..; call`): it is `void`; this reimplementation leaves EAX alone too (checked in the lab with a chosen entry EAX).
// The body is the original's instruction sequence in an __asm block (exact x87 results, NaN payloads, FXCH order).
// Verified in the function lab (tests/lab/v2mmul.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall v2mmul(void* /*v*/, const void* /*m*/) {
    __asm {
        fld   dword ptr [ecx]
        fld   dword ptr [ecx + 4]
        fld   st(0)
        fmul  dword ptr [edx + 8]
        fld   st(2)
        fmul  dword ptr [edx]
        faddp st(1), st(0)
        fstp  dword ptr [ecx]
        fmul  dword ptr [edx + 0xC]
        fxch  st(1)
        fmul  dword ptr [edx + 4]
        faddp st(1), st(0)
        fstp  dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
