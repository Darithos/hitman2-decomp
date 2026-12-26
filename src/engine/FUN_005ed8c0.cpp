// FUN_005ed8c0 -- 0x005ED8C0 -- scalar deleting destructor (slot 0 of the class with vtable 0x00661810): run the destructor body 0x005ED8E0 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall FUN_005ed8c0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005ED8E0(this);                                   // __thiscall, no stack argument (plain RET; its [esp+0x14] reads are its own locals), result dead
//   if (flags & 1) 0x005F4400(this);                    // operator_delete: __cdecl, `push esi ; call ; add esp,4`; result dead
//   return this;
//
// The flag is read at [esp+8] (one push of ESI deeper than at entry), one byte, bit 0 only. Referenced only from the vtable (data ref 0x00661810).
// Verified in the function lab (tests/lab/FUN_005ed8c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005ed8c0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005ED8E0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
