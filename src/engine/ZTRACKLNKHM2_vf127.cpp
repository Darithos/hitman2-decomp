// ZTRACKLNKHM2 vtable slot 127 -- 0x00509790 -- scalar deleting destructor: run the destructor body, free the object when bit 0 of the flags is set.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf127(ZTRACKLNKHM2* this, uint32_t flags);     // RET 4; EAX = this (always, NOT void)
//
// callThis(0x005097B0, this);                              // destructor body (__thiscall, no stack args, plain RET); result ignored
// if (flags & 1) callCdecl(0x0043EE40, this);              // free (__cdecl, 1 stack arg: `push esi; call; add esp,4`); result ignored
// return this;                                             // `mov eax,esi`
//
// Only the low bit of the flags byte at [esp+8] is tested (`test byte ptr [esp+8],1`). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005097B0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
