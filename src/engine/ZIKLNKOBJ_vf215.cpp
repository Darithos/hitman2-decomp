// ZIKLNKOBJ vtable slot 215 -- 0x00470C80 -- reset: vf243(), vf254(), then clear the sub-object at this+0x153 (0x0046F9B0) and the dword at this+0x105.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf215(ZIKLNKOBJ* this);                       // plain RET; EAX = the result of the 0x0046F9B0 call
//
// this.vf243();  this.vf254();                                               // slots 0x3CC / 4 and 0x3F8 / 4; results are overwritten by the next call
// r = 0x0046F9B0(ECX = this + 0x153);                                        // __thiscall, no stack args
// *(uint32_t*)(this + 0x105) = 0;                                            // AFTER the call, 4 bytes at an unaligned offset
// return r;
//
// EAX AT THE RET: the result of 0x0046F9B0 stays in EAX (`mov [esi+0x105],0` does not touch it). 0x0046F9B0 overwrites EAX completely (`xor eax,eax` before any ret, and nothing
// writes EAX afterwards, so it always returns 0), so the vf243 / vf254 results (both can return their entry EAX unchanged) never reach the RET and need no EAX preload.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf215.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf215(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 243);
    h2::vcall<uint32_t>(self, 254);
    const uint32_t r = h2::callThis<uint32_t>(0x0046F9B0, static_cast<uint8_t*>(self) + 0x153);
    wr<uint32_t>(self, 0x105, 0u);
    return r;
}

} // namespace h2::impl
