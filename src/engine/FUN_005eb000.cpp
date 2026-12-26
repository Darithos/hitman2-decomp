// FUN_005eb000 -- 0x005EB000 -- SDL engine scalar deleting destructor (vtable data reference 0x00661420): run the destructor body 0x005EB020 and, when bit 0 of the flag is set, free the object.
//
//   void* __thiscall FUN_005eb000(void* this, uint32_t flags);     // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005EB020(this) ;                                // __thiscall, no stack argument, plain RET (158 bytes); its result is not used
//   if (flags & 1) 0x005F4400(this) ;                 // `test byte ptr [esp+8],1` ; __cdecl (`push esi ; call ; add esp,4`), the delete helper; its result is dead
//   return this ;
// Verified in the function lab (tests/lab/FUN_005eb000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005eb000(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005EB020, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
