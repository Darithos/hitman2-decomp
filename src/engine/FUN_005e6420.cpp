// FUN_005e6420 -- 0x005E6420 -- scalar deleting destructor of the SDL string: destroy the string, free the object when bit 0 of the flag is set; returns this.
//
//   uint32_t __thiscall FUN_005e6420(void* this, uint32_t flags);      // RET 4 (callers 0x005E4AE0 / 0x005E4B80 push 0 or 1); EAX = this (`mov eax,esi`, full)
//
//   0x005D6260(this) ;                     // __thiscall, no stack argument, plain RET (reads ECX), result dead
//   if (flags & 1) 0x005F4400(this) ;      // __cdecl (plain RET, caller does `add esp,4`; ECX overwritten at its first instruction), result dead
//   return this ;
//
// Verified in the function lab (tests/lab/FUN_005e6420.cpp: both callees mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6420(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005D6260, self);
    if ((flags & 1u) != 0u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
