// ZWINOBJ vtable slot 127 -- 0x004B93A0 -- scalar deleting destructor: run the destructor body 0x004B93C0, free the object when bit 0 of the flags is set, return this.
//
//   ZWINOBJ* __thiscall ZWINOBJ_vf127(ZWINOBJ* this, uint32_t flags);        // RET 4; EAX = this (ALWAYS, also after the object was freed)
//
// callThis(0x004B93C0, this);                         // the destructor body (__thiscall, no stack arguments, plain RET; its result is ignored)
// if (flags & 1) callCdecl(0x0043EE40, this);         // the engine's free routine (__cdecl: plain RET, the caller pops the one argument); its result is ignored
// return this;
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Verified in the function lab (tests/lab/ZWINOBJ_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJ_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004B93C0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
