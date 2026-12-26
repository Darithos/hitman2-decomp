// ZItemWeapon vtable slot 127 -- 0x00475C40 -- scalar deleting destructor: run the destructor body 0x00475C60, free the object when bit 0 of flags is set.
//
//   uint32_t __thiscall ZItemWeapon_vf127(ZItemWeapon* this, uint32_t flags);                    // RET 4; only bit 0 of the low byte of flags is tested
//
// 0x00475C60.thiscall(this);  if (flags & 1) 0x0043EE40.cdecl(this);  return this;                // EAX = this (mov eax,esi)
// Verified in the function lab (tests/lab/ZItemWeapon_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00475C60, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
