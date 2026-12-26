// ZROOM vtable slot 127 -- 0x0044E3D0 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flag argument is set.
//
//   ZROOM* __thiscall ZROOM_vf127(ZROOM* this, uint8_t flags);   // RET 4; EAX = this (ESI = ECX at entry)
//
// 1. callThis(0x0044E3F0, this)                      (ZROOM destructor body, __thiscall, no stack args)
// 2. if (flags & 1)  callCdecl(0x0043EE40, this)     (free / delete: __cdecl, one stack argument, caller pops it; result ignored)
// 3. return this
// The original tests `byte ptr [esp+8]` bit 0 only, so only bit 0 of the argument matters. Verified in the function lab (tests/lab/ZROOM_vf127.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0044E3F0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
