// ZTreeGroup vtable slot 224 -- 0x004566D0 -- scalar-deleting-destructor stub: run the destructor body (0x004566C0), free `this` when bit 0 of the argument is set, return this.
//
//   ZTreeGroup* __thiscall ZTreeGroup_vf224(ZTreeGroup* this, uint32_t flags);             // RET 4; EAX = this
//
// callThis(0x004566C0, this);                        // destructor body (sets the base vtable), result ignored
// if (flags & 1) delete(this);                       // 0x004029D0, __cdecl with one stack argument (the caller pops it); its result is ignored
// return this;                                       // EAX = this on both paths
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Verified in the function lab (tests/lab/ZTreeGroup_vf224.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf224(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004566C0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
