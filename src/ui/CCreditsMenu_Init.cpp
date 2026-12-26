// CCreditsMenu_Init -- 0x00550D40 -- Init of CCreditsMenu (vtable slot 32 of the vtable 0x0065C488 that the constructor stores at 0x00552161; no direct caller): run the base init
// 0x0054BD70, the menu's own 0x00550C90, then 0x0054BEC0 and return its result.
//
//   uint32_t __thiscall CCreditsMenu_Init(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = the result of 0x0054BEC0
//
//   0x0054BD70(this, a1, a2);        // __thiscall, RET 8 (259 bytes, reads ECX first); `push edi ; push eax ; mov esi,ecx ; call`; result dead
//   0x00550C90(this, a2);            // __thiscall, RET 4; result dead
//   return 0x0054BEC0(this);         // __thiscall, no stack argument, plain RET; `mov ecx,esi ; call`, then `pop edi ; pop esi ; ret 8` (EAX untouched)
//
// Callee-EAX: 0x0054BEC0 starts `sub esp,0x14 ; push esi ; mov esi,ecx ; mov eax,[esi]`, so the EAX it was called with never reaches its ret (its ret leaves the result of a virtual call
// with AX replaced by the x87 status word, or `mov [esi+0x97],..` paths after it): a plain call is exact.
// Verified in the function lab (tests/lab/CCreditsMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCreditsMenu_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    h2::callThis<uint32_t>(0x00550C90, self, a2);
    return h2::callThis<uint32_t>(0x0054BEC0, self);
}

} // namespace h2::impl
