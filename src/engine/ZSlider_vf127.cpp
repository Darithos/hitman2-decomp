// ZSlider::vf127 (the scalar deleting destructor) -- 0x004C2FC0 -- run the ZSlider destructor body, then free the object when bit 0 of the flags argument is set.
//
//   uint32_t __thiscall ZSlider_vf127(ZSlider* this, uint32_t flags);         // RET 4; EAX = this (also after the free: MOV EAX,ESI is the last write)
//
// 0x004C2FE0(this)        (__thiscall, no stack args, plain RET; the destructor body. Result ignored: EAX is overwritten by MOV EAX,ESI)
// if (flags & 1) 0x0043EE40(this)   (__cdecl, one stack argument, the caller pops it with ADD ESP,4; the free routine. Result ignored)
// return this;
// Only bit 0 of the flags is tested (`test byte ptr [esp+8],1`: the low byte's bit 0). Verified in the function lab (tests/lab/ZSlider_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004C2FE0, self);
    if ((flags & 1u) != 0) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
