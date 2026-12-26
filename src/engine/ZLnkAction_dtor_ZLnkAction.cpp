// ZLnkAction::~ZLnkAction -- 0x00484B80 -- scalar deleting destructor (vtable 0x0064B378, slot 2): set the vtable to 0x0064B380 and, when bit 0 of the flag argument is set, free the object.
// Returns this.
//
//   void* __thiscall ZLnkAction_dtor(void* this, uint32_t flags);   // RET 4 (vtable-only, no direct caller); EAX = this (`mov eax,esi`, all of EAX)
//
//   [this] = 0x0064B380 ;
//   if (flags & 1) 0x004029D0(this);        // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZLnkAction_dtor_ZLnkAction.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZLnkAction_dtor_ZLnkAction(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x0064B380u);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
