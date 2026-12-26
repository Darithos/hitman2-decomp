// FUN_005d4700 -- 0x005D4700 -- scalar deleting destructor (scriptdll.h; referenced only by a vtable, data ref 0x00660FB8): run the destructor body 0x005D4720 and, when bit 0 of the
// flag argument is set, free the object with the script VM's free 0x005F4400. Returns this.
//
//   void* __thiscall FUN_005d4700(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on both paths, all of EAX)
//
//   0x005D4720(this);                                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   if (flags & 1) 0x005F4400(this);                   // __cdecl, one argument (`push esi ; call ; add esp,4`); its result is dead
//   return this;
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`).
// Verified in the function lab (tests/lab/FUN_005d4700.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005d4700(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005D4720, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
