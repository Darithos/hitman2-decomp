// CEndCredits_Init -- 0x00551220 -- Init of CEndCredits (vtable slot 32 of the vtable 0x0065C548 that the constructor stores at 0x005521E1; no direct caller): run the base init
// 0x0054BD70, then the class's own 0x00551110 and return its result.
//
//   uint32_t __thiscall CEndCredits_Init(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = the result of 0x00551110
//
//   0x0054BD70(this, a1, a2);        // __thiscall, RET 8 (259 bytes, reads ECX first); `push edi ; push eax ; mov esi,ecx ; call`; result dead
//   return 0x00551110(this, a2);     // __thiscall, RET 4; `push edi ; mov ecx,esi ; call`, then `pop edi ; pop esi ; ret 8` (EAX untouched)
//
// Callee-EAX: 0x00551110 starts `sub esp,8 ; push esi ; mov esi,ecx ; mov eax,[esi+0x6e]`, so the EAX it was called with never reaches its ret (which leaves the result of
// `call 0x004206E0` after `mov [esi+0x9c],ax`): a plain call is exact.
// Verified in the function lab (tests/lab/CEndCredits_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CEndCredits_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    return h2::callThis<uint32_t>(0x00551110, self, a2);
}

} // namespace h2::impl
