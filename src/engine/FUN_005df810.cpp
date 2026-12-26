// FUN_005df810 -- 0x005DF810 -- scalar-deleting destructor of a script-VM host class (hostinterface.cpp): run the destructor body (0x005DF830), free `this` with the script VM's free
// (0x005F4400) when bit 0 of the argument is set, return this.
//
//   void* __thiscall FUN_005df810(void* this, uint32_t flags);       // RET 4; EAX = this (ESI) on both paths
//
//   0x005DF830(this) ;                       // __thiscall, no stack args, plain RET (own SEH frame); its result is ignored
//   if (flags & 1) 0x005F4400(this) ;        // __cdecl, one stack argument (`push esi ; call ; add esp,4`); result ignored (`mov eax,esi` follows)
//   return this ;
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Verified in the function lab (tests/lab/FUN_005df810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df810(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005DF830, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
