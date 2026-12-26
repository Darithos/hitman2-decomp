// FUN_00551970 -- 0x00551970 -- key handler of an optionsmenu.cpp menu class (vtable slot 38 of the vtable 0x0065C608 that the constructor stores at 0x00552256; its scalar deleting
// destructor is FUN_00552550; no direct caller): key 0x105 first runs 0x00551580, then every key goes to the base handler 0x0054C6C0.
//
//   uint32_t __thiscall FUN_00551970(void* this, uint32_t key);    // RET 4 (`ret 0x4`, ECX = this); EAX = the result of 0x0054C6C0
//
//   if (key == 0x105) 0x00551580(this);          // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead (`call` with ESI still holding this)
//   return 0x0054C6C0(this, key);                // __thiscall, RET 4; `push edi ; mov ecx,esi ; call`
//
// Callee-EAX: 0x0054C6C0 starts `mov eax,[esp+4]`, so the EAX it was called with never reaches its ret: a plain call is exact.
// Verified in the function lab (tests/lab/FUN_00551970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00551970(void* self, void* /*edx*/, uint32_t key) {
    if (key == 0x105u) h2::callThis<uint32_t>(0x00551580, self);
    return h2::callThis<uint32_t>(0x0054C6C0, self, key);
}

} // namespace h2::impl
