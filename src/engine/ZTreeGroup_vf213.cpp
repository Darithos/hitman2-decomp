// ZTreeGroup vtable slot 213 -- 0x004566A0 -- scalar-deleting-destructor stub: reset the vtable pointer, free `this` when bit 0 of the argument is set, return this.
//
//   ZTreeGroup* __thiscall ZTreeGroup_vf213(ZTreeGroup* this, uint32_t flags);             // RET 4; EAX = this
//
// *(uint32_t*)this = 0x006465A4;                     // base vtable
// if (flags & 1) delete(this);                       // 0x004029D0, __cdecl with one stack argument (the caller pops it); its result is ignored
// return this;                                       // EAX = this on both paths
// Only bit 0 of the low byte is tested (`test byte [esp+4],1`). Verified in the function lab (tests/lab/ZTreeGroup_vf213.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf213(void* self, void* /*edx*/, uint32_t flags) {
    wr<uint32_t>(self, 0, 0x006465A4u);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
