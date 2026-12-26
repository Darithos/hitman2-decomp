// ZItemTemplateAmmo vtable slot 127 -- 0x004785E0 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flag is set.
//
//   void* __thiscall ZItemTemplateAmmo_vf127(ZItemTemplateAmmo* this, uint32_t flags);   // RET 4; EAX = this (the object pointer), on both paths
//
//   0x00478600(this)                 (__thiscall, no stack args: the destructor body; result ignored)
//   if (flags & 1) 0x0043EE40(this)  (__cdecl, one stack arg, caller pops: the delete / free helper; result ignored)
//   return this;
// The original only tests the low byte of the argument (`test byte ptr [esp+8],1`), so only bit 0 matters.
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf127.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZItemTemplateAmmo_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00478600, self);
    if ((flags & 1u) != 0u) h2::callCdecl<void>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
