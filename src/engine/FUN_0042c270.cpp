// FUN_0042c270 -- 0x0042C270 -- scalar deleting destructor (slot 0 of the class with vtable 0x0063F658): run the destructor body 0x0042C290 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall FUN_0042c270(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX); referenced only from the vtable (data ref 0x0063F658)
//
//   0x0042C290(this);                                 // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// `test byte ptr [esp+8],1` reads one byte of the flag argument. ESI is saved/restored (push/pop); nothing else observable.
// Verified in the function lab (tests/lab/FUN_0042c270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0042c270(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0042C290, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
