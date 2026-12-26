// ZWINOBJSPRITEHOLDER vtable slot 62 -- 0x00402120 -- scalar deleting destructor: destructor body (0x005ADE90), then (if bit 0 of flags) free the object (0x004029D0). Returns this.
//
//   ZWINOBJSPRITEHOLDER* __thiscall ZWINOBJSPRITEHOLDER_vf062(ZWINOBJSPRITEHOLDER* this, uint32_t flags);      // RET 4; EAX = this
//
// 1. 0x005ADE90 (thiscall, ECX = this, no arguments; plain RET)
// 2. if (flags & 1)  0x004029D0 (__cdecl, caller pops with `add esp,4`) with (this)         -- only bit 0 (the original tests the low byte of the argument with `test byte [..],1`)
// Returns EAX = this (`mov eax,esi` after the optional free): the original is not void, callers read it.
//
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf062.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf062(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005ADE90, self);
    if ((flags & 1u) != 0) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
