// ZIKLNKOBJ vtable slot 221 -- 0x00470710 -- like vf220 but the result buffer is the FIRST argument and 36 bytes large.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf221(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = the result of the 0x00613A10 call
//
// uint32_t buf[9];                                                                          // the original's `sub esp,0x24`, uninitialised, freed after the call
// return 0x00613A10(ECX = this->0x6C, /*first = top*/ buf, a2, a1, this);                   // __thiscall, RET 0x10; the original pushes this, a1, a2, buf in that order
//
// R2: the callee gets the address of the original's 36-byte frame region (`lea eax,[esp+0xc]` after `sub esp,0x24 ; push ecx ; push eax ; push edx`), so buf is exactly 36 bytes.
// EAX AT THE RET: the result of 0x00613A10 (it starts with `mov eax,0x1200`, i.e. never depends on the caller's EAX); the following `add esp,0x24` does not touch EAX.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf221.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf221(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t buf[9];                                            // 36 bytes: the original's frame
    return h2::callThis<uint32_t>(0x00613A10, rdp(self, 0x6C), static_cast<void*>(buf), a2, a1, static_cast<const void*>(self));
}

} // namespace h2::impl
