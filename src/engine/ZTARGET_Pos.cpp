// ZTARGET_Pos -- 0x0046FD80 -- (callers 0x00471149, 0x00484681, 0x00464E55, 0x00481CF2: `mov ecx,esi ; call`, then `test eax,eax`) pointer to the position stored at this+0x25, or null
// when the first dword is the "no position" marker 0x7FFFFFFF.
//
//   void* __thiscall ZTARGET_Pos(void* this);        // plain RET, no stack argument; EAX = (this + 0x25) or 0 (all of EAX, a branch-free select)
//
//   edx = [this+0x25] ; eax = this + 0x25 ; ecx = -(edx != 0x7FFFFFFF) ... : `xor ecx,ecx ; cmp edx,0x7FFFFFFF ; setz cl ; dec ecx ; and eax,ecx`  ->  EAX = (v == 0x7FFFFFFF) ? 0 : this+0x25
//
// Verified in the function lab (tests/lab/ZTARGET_Pos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZTARGET_Pos(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x25);
    const uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x25u;
    const uint32_t mask = (v == 0x7FFFFFFFu) ? 0u : 0xFFFFFFFFu;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(p & mask));
}

} // namespace h2::impl
