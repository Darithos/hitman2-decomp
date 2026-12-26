// ZIKLNKOBJ vtable slot 220 -- 0x004706E0 -- like vf219 but the middle argument is the address of a 12-byte local result buffer.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf220(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = the result of the 0x00613A10 call
//
// uint32_t buf[3];                                                                          // the original's `sub esp,0xc`, uninitialised, freed after the call
// return 0x00613A10(ECX = this->0x6C, /*first = top*/ a2, buf, a1, this);                   // __thiscall, RET 0x10
//
// R2: the callee gets the address of the original's 12-byte frame region (`lea edx,[esp+8]` right after `sub esp,0xc ; push ecx ; push eax`), so buf is exactly 12 bytes.
// EAX AT THE RET: the result of 0x00613A10 (it starts with `mov eax,0x1200`, i.e. never depends on the caller's EAX); the following `add esp,0xc` does not touch EAX.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf220(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t buf[3];                                            // 12 bytes: the original's frame
    return h2::callThis<uint32_t>(0x00613A10, rdp(self, 0x6C), a2, static_cast<void*>(buf), a1, static_cast<const void*>(self));
}

} // namespace h2::impl
