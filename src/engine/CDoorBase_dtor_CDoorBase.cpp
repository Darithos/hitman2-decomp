// CDoorBase::~CDoorBase (scalar deleting destructor) -- 0x004CD5E0 -- (vtable 0x00652C98 slot 4: 0x652C98 + 0x10 = 0x00652CA8) run the destructor body 0x004CD600 and, when bit 0 of the flag is set,
// free the object. Returns this.
//
//   void* __thiscall CDoorBase_dtor_CDoorBase(void* this, uint32_t flags);      // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004CD600(this);                                  // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                   // operator delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/CDoorBase_dtor_CDoorBase.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CDoorBase_dtor_CDoorBase(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004CD600, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
