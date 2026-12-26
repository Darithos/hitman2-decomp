// FUN_0045e2e0 -- 0x0045E2E0 -- difference of two dwords through pointers: `*dst = *src1 - *src2`, returns dst.
//   `mov eax,ecx ; mov ecx,[edx] ; mov edx,[esp+4] ; sub ecx,[edx] ; mov [eax],ecx ; ret 4`
// Callers (0x0045DBD7, 0x0045DFDD, 0x0045E045, 0x00481FC1, 0x004ADB84, 0x004B3D54, 0x004B3ED0, 0x00545EC6): `lea edx,[obj+0x38] ; lea ecx,[esp+N] ; push <ptr> ; call` -- ECX = destination
// temporary, EDX = first source pointer, ONE stack argument (second source pointer).
//
//   void* __fastcall FUN_0045e2e0(void* dst /*ECX*/, const void* src1 /*EDX*/, const void* src2);   // TRUE REGISTER CONVENTION: ECX and EDX are both inputs; RET 4 (src2)
//
//   *(uint32_t*)dst = *(uint32_t*)src1 - *(uint32_t*)src2;  return dst;     // both sources are read before the store (dst may alias either one); EAX = ECX = dst, all of EAX
//
// Verified in the function lab (tests/lab/FUN_0045e2e0.cpp, aliasing cases included). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0045e2e0(void* dst, const void* src1, const void* src2) {
    const uint32_t a = h2::rd<uint32_t>(src1, 0);
    const uint32_t b = h2::rd<uint32_t>(src2, 0);
    h2::wr<uint32_t>(dst, 0, a - b);
    return dst;
}

} // namespace h2::impl
