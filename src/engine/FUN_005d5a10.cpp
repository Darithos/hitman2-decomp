// FUN_005d5a10 -- 0x005D5A10 -- scalar deleting destructor (slot 0 of an SDL script engine class, vtable data reference 0x00661110 only): run the destructor body 0x005D5A30 and, when bit 0 of the
// flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005d5a10(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX); no direct caller (vtable slot only)
//
//   0x005D5A30(this);                                 // __thiscall, no stack argument, plain RET: itself a `jmp 0x005DE610` thunk (the base destructor body); its result is dead
//   if (flags & 1) 0x005F4400(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Same shape (and same bytes) as FUN_005d5e10, FUN_00410cb0.
// Verified in the function lab (tests/lab/FUN_005d5a10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005d5a10(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005D5A30, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
