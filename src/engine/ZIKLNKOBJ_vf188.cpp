// ZIKLNKOBJ vtable slot 188 -- 0x00470EB0 -- ask the helper object at this+0x6C (0x00613FB0); when it answers "no" (AL == 0) fall back to 0x0047BD30.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf188(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);    // RET 0xC; EAX = the result of the LAST call made, see below
//
// r = 0x00613FB0(ECX = this->0x6C, /*first = top*/ this, a1, a2, a3);          // __thiscall, RET 0x10
// if (AL(r) != 0) return r;                                                    // only AL is tested; the full EAX stays as the callee left it
// return 0x0047BD30(ECX = this, a1, a2, a3);                                   // __thiscall (ECX is loaded but never read), RET 0xC; the real callee fills the 4 dwords at a1 and returns a1
//
// EAX AT THE RET: the result of whichever call was last. Neither callee depends on the caller's EAX: 0x00613FB0 and 0x0047BD30 both start by overwriting EAX completely
// (`mov eax,[ebx+8]` / `mov eax,[esp+4]`) before any branch, so plain calls reproduce the original's EAX including bits 8..31.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf188(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t r = h2::callThis<uint32_t>(0x00613FB0, rdp(self, 0x6C), static_cast<const void*>(self), a1, a2, a3);
    if ((r & 0xFFu) != 0) return r;
    return h2::callThis<uint32_t>(0x0047BD30, self, a1, a2, a3);
}

} // namespace h2::impl
