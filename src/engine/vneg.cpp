// vneg -- 0x005C1F30 -- 3D float vector negation: dst = -src (three floats), the x87 way.
//
//   void __fastcall vneg(void* dst /*ECX*/, const void* src /*EDX*/);    // register convention: ECX and EDX are inputs, no stack argument, plain RET
//
//   dst[i] = -src[i]   for i = 0..2                    // `fld [src+4i]; fchs; fstp [dst+4i]`: a signalling NaN comes back quiet (the FLD), the sign bit is flipped
//
// The original never writes EAX and its callers RELY on that: 0x005C592C-0x005C5942 keep a live pointer in EAX across three vneg calls (`call vneg; mov edx,eax; ... call vneg`).
// This reimplementation is an __asm-only body that touches nothing but ECX/EDX and the FPU, and the lab compares the full EAX against a chosen entry value to prove that the compiled
// code leaves EAX alone. (If a future build clobbers EAX here, callers break.)
// The body is the original's instruction sequence in an __asm block (exact x87 results, NaN payloads, load/store order; dst may equal src).
// Verified in the function lab (tests/lab/vneg.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall vneg(void* /*dst*/, const void* /*src*/) {
    __asm {
        fld   dword ptr [edx]
        fchs
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fchs
        fstp  dword ptr [ecx + 4]
        fld   dword ptr [edx + 8]
        fchs
        fstp  dword ptr [ecx + 8]
    }
}

} // namespace h2::impl
