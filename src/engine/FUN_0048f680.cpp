// FUN_0048f680 -- 0x0048F680 -- fixed-point (Q10) multiply: *out = (int32)(((int64)*a * (int64)*b) >> 10); returns out. Eight callers in FrameUpdate.
//
//   void* __fastcall FUN_0048f680(void* out /*ECX*/, const int32_t* a /*EDX*/, const int32_t* b /*stack*/);     // a TRUE register convention: ECX and EDX are inputs; RET 4; EAX = out
//
//   mov eax,[edx] ; push esi ; mov esi,ecx ; mov ecx,[esp+8] ; imul dword ptr [ecx]     ; EDX:EAX = *a * *b (signed 64-bit)
//   mov ecx,10 ; call 0x005A2350 (__allshr: EDX:EAX >>= CL arithmetic) ; [esi] = EAX ; return esi
// Evidence: caller 0x0048ED75 loads `lea edx,[esp+0x34] ; lea ecx,[esp+0x14]` and pushes the result of 0x00460970 (a pointer) before the call, then reads `[eax]` (= out).
// __allshr is a pure helper (CMP CL ; SHRD/SAR; no memory, no side effect): it is not mocked, the original runs it for real; here the same shift is written inline (low dword of the
// arithmetic 64-bit shift right by 10). Reads happen before the write (out may alias a or b).
// Verified in the function lab (tests/lab/FUN_0048f680.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0048f680(void* out, void* edx, void* b) {
    const int32_t x = h2::rd<int32_t>(edx, 0);
    const int32_t y = h2::rd<int32_t>(b, 0);
    const int64_t p = (int64_t)x * (int64_t)y;
    h2::wr<uint32_t>(out, 0, (uint32_t)(p >> 10));
    return out;
}

} // namespace h2::impl
