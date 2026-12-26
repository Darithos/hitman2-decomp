// ZLIST vtable slot 127 -- 0x00444DD0 -- scalar deleting destructor: destructor body (0x00444DF0), then (if bit 0 of flags) free the object (0x0043EE40). Returns this.
//
//   ZLIST* __thiscall ZLIST_vf127(ZLIST* this, uint32_t flags);      // RET 4; EAX = this
//
// 1. 0x00444DF0 (thiscall, ECX = this, no arguments)
// 2. if (flags & 1)  0x0043EE40 (__cdecl, caller pops) with (this)         -- only bit 0 (the original tests the low byte of the argument with `test byte [..],1`)
// Returns EAX = this (the original is not void: callers read it).
//
// Verified in the function lab (tests/lab/ZLIST_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00444DF0, self);
    if ((flags & 1u) != 0) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
