// FUN_00580100 -- 0x00580100 -- scalar deleting destructor of the Scene script interface (vtable slot 0 of the stored vtable 0x0065D968, data reference 0x0065D968): run the base destructor
// body 0x00567410, free `this` when bit 0 of the argument is set, return this.
//
//   ZScriptSceneInterface_t* __thiscall FUN_00580100(ZScriptSceneInterface_t* this, uint32_t flags);     // RET 4; EAX = this
//
// callThis(0x00567410, this);                        // base destructor body (`mov [ecx],0x0065D648 ; ret`), thiscall, no stack argument, plain RET; its result is ignored
// if (flags & 1) delete(this);                       // 0x004029D0, __cdecl with one stack argument (the caller pops it); its result is ignored
// return this;                                       // EAX = this on both paths
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Verified in the function lab (tests/lab/FUN_00580100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00580100(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00567410, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
