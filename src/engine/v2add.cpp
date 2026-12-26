// v2add -- 0x005C39A0 -- 2D float vector accumulate: dst += src (two floats), the x87 way.
//
//   void __fastcall v2add(void* dst /*ECX*/, const void* src /*EDX*/);    // register convention: ECX and EDX are inputs, no stack argument, plain RET
//
//   dst[0] = dst[0] + src[0];  dst[1] = src[1] + dst[1];      // `fld [dst]; fadd [src]; fstp [dst]` then `fld [src+4]; fadd [dst+4]; fstp [dst+4]`: the operand order of the SECOND
//                                                             // component is reversed (matters for which NaN payload the x87 returns); one rounding to float each
//
// The original never writes EAX (callers: `lea edx,..; lea ecx,..; call`): it is `void`. EAX is left alone by this reimplementation too (an __asm-only body that touches no
// register but ECX/EDX; the lab compares the full EAX against an entry value it chooses). A caller that returns right after the call (0x004BA513) passes this EAX up unchanged.
// The body is the original's instruction sequence in an __asm block (exact x87 results, NaN payloads, load/store order; dst may equal src).
// Verified in the function lab (tests/lab/v2add.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall v2add(void* /*dst*/, const void* /*src*/) {
    __asm {
        fld   dword ptr [ecx]
        fadd  dword ptr [edx]
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fadd  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 4]
    }
}

} // namespace h2::impl
