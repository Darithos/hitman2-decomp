// vmul -- 0x005C1F50 -- 3D float vector component product in place: dst *= src (three floats), the x87 way.
//
//   void __fastcall vmul(void* dst /*ECX*/, const void* src /*EDX*/);    // register convention: ECX and EDX are inputs, no stack argument, plain RET
//
//   dst[0] = dst[0] * src[0];  dst[1] = src[1] * dst[1];  dst[2] = src[2] * dst[2];     // the first product has dst first, the other two src first (NaN payload choice of the x87)
//
// The original never writes EAX (callers: `lea edx,[edi+0x84]; lea ecx,[esp+0x34]; call`): it is `void`; this reimplementation leaves EAX alone too (checked in the lab with a chosen
// entry EAX: a caller may keep a live value in EAX across the call, as the callers of vneg do).
// The body is the original's instruction sequence in an __asm block (exact x87 results, NaN payloads, load/store order; dst may equal src).
// Verified in the function lab (tests/lab/vmul.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall vmul(void* /*dst*/, const void* /*src*/) {
    __asm {
        fld   dword ptr [ecx]
        fmul  dword ptr [edx]
        fstp  dword ptr [ecx]
        fld   dword ptr [edx + 4]
        fmul  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 4]
        fld   dword ptr [edx + 8]
        fmul  dword ptr [ecx + 8]
        fstp  dword ptr [ecx + 8]
    }
}

} // namespace h2::impl
