// FUN_005d57b0 -- 0x005D57B0 -- scalar deleting destructor (vtable slot at 0x006610DC, SDL/script-engine class): run the destructor body 0x005E4910 and, when bit 0 of the flag argument is
// set, free the object. Returns this.
//
//   void* __thiscall FUN_005d57b0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005E4910(this);                       // __thiscall, no stack argument, plain RET (the destructor body, SEH frame, reads ECX); its result is dead
//   if (flags & 1) 0x005F4400(this);        // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// No direct caller (vtable data reference only): ECX = this saved into ESI, one stack argument tested with `test byte ptr [esp+8],1` (the low byte: the same bit), `RET 4`.
// Verified in the function lab (tests/lab/FUN_005d57b0.cpp; the destructor body is mocked: it is an SEH function that frees memory). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005d57b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005E4910, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
