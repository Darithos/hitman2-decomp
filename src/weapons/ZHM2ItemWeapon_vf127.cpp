// ZHM2ItemWeapon vtable slot 127 -- 0x00503F20 -- scalar deleting destructor: run the destructor body (0x00503F40), free the object when bit 0 of the flags is set.
//
//   uint32_t __thiscall ZHM2ItemWeapon_vf127(ZHM2ItemWeapon* this, uint32_t flags);   // RET 4; EAX = this (the object pointer, full 32 bits)
//
// 0x00503F40(this)                 -- __thiscall, no stack arguments (a 5-byte thunk that jumps to the base destructor)
// if (flags & 1) 0x0043EE40(this)  -- __cdecl free/delete (the original does `add esp,4` after it); only the low bit of the low byte of `flags` is tested
// return this
// Verified in the function lab (tests/lab/ZHM2ItemWeapon_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2ItemWeapon_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00503F40, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
