// FUN_00551530 -- 0x00551530 -- Init of an optionsmenu.cpp menu class (vtable slot 32 of the vtable 0x0065C608 that the constructor stores at 0x00552256; its scalar deleting destructor is
// FUN_00552550; no direct caller): run the base init 0x0054BD70, the class's own 0x005514F0, then 0x0054BEC0 and return its result.
//
//   uint32_t __thiscall FUN_00551530(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = the result of 0x0054BEC0
//
//   0x0054BD70(this, a1, a2);        // __thiscall, RET 8 (259 bytes, reads ECX first); `push edi ; push eax ; mov esi,ecx ; call`; result dead
//   0x005514F0(this, a2);            // __thiscall; ends in a computed tail jump `jmp [eax+0xc0]` whose target pops the one stack argument (nothing cleans it after the call): arity 1
//   return 0x0054BEC0(this);         // __thiscall, no stack argument, plain RET; `mov ecx,esi ; call`, then `pop edi ; pop esi ; ret 8` (EAX untouched)
//
// Callee-EAX: 0x0054BEC0 starts `sub esp,0x14 ; push esi ; mov esi,ecx ; mov eax,[esi]`, so the EAX it was called with never reaches its ret: a plain call is exact.
// Verified in the function lab (tests/lab/FUN_00551530.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00551530(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    h2::callThis<uint32_t>(0x005514F0, self, a2);
    return h2::callThis<uint32_t>(0x0054BEC0, self);
}

} // namespace h2::impl
