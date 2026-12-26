// ZIKLNKOBJ vtable slot 127 -- 0x004701B0 -- the scalar deleting destructor: run the destructor body, free the object when bit 0 of the flags is set, return this.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf127(ZIKLNKOBJ* this, uint32_t flags);       // RET 4; EAX = this (mov eax,esi)
//
// 0x004705C0(this)               (__thiscall, no stack args, plain RET: the destructor body; result ignored)
// if (flags & 1) 0x0043EE40(this) (__cdecl, one stack arg popped by the caller (`add esp,4`): the delete/free helper; result ignored)
// return this;
//
// EAX AT THE RET: `mov eax,esi` after the (optional) free call: the full `this` pointer, not any callee's result.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004705C0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
