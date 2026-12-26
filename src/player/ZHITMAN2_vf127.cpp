// ZHITMAN2 vtable slot 127 -- 0x00511B70 -- scalar deleting destructor: run the destructor body, free the object when bit 0 of the flag is set, return this.
//
//   void* __thiscall ZHITMAN2_vf127(ZHITMAN2* this, uint32_t flags);   // RET 4; EAX = this
//
// callThis(0x00511B90, this);                       // destructor body (__thiscall, no arguments, RET)
// if (flags & 1) callCdecl(0x0043EE40, this);       // free (__cdecl, 1 stack argument; the caller pops it: `add esp,4`)
// return this;                                      // `mov eax,esi` after both calls: the callees' results are not returned
// Only bit 0 of the flag byte is tested (`test byte ptr [esp+8],1`). Verified in the function lab (tests/lab/ZHITMAN2_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHITMAN2_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00511B90, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
