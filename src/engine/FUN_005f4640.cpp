// FUN_005f4640 -- 0x005F4640 -- scalar deleting destructor: run the destructor body 0x005F4660 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005f4640(void* this, uint32_t flags);      // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x005F4660(this);                                  // __thiscall, no stack argument, plain RET (reads ECX); its result is dead here (EAX = this afterwards)
//   if (flags & 1) 0x005F4400(this);                   // `test byte ptr [esp+8],1`: bit 0 only; operator_delete, __cdecl (`push esi ; call ; add esp,4`)
//   return this;
//
// No direct caller: referenced only from the vtable cell 0x00661F5C.
// Verified in the function lab (tests/lab/FUN_005f4640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f4640(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005F4660, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
