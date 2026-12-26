// FUN_005f98b0 -- 0x005F98B0 -- scalar deleting destructor (vtable slot, data xref 0x00662220; the body 0x005F98D0 sets vtable 0x006621D8): run the destructor body 0x005F98D0 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005f98b0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX); referenced only from vtables (no direct caller)
//
//   0x005F98D0(this);                                       // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x005F4400(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// The flag is tested with `test byte ptr [esp+8],1` (bit 0 of the low byte, same thing as bit 0 of the dword).
// Verified in the function lab (tests/lab/FUN_005f98b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f98b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005F98D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
