// ZItemTemplate vtable slot 127 -- 0x00472B10 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flag is set.
//
//   uint32_t __thiscall ZItemTemplate_vf127(ZItemTemplate* this, uint32_t flags);   // RET 4; EAX = this (the object pointer), on both paths
//
//   0x00472B30(this)                 (__thiscall, no stack args: the destructor body)
//   if (flags & 1) 0x0043EE40(this)  (__cdecl, one stack arg, caller pops: the delete / free helper)
//   return this;
// The original only tests the low byte of the argument (`test byte ptr [esp+8],1`), so only bit 0 matters.
// Verified in the function lab (tests/lab/ZItemTemplate_vf127.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00472B30, self);
    if ((flags & 1u) != 0u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
