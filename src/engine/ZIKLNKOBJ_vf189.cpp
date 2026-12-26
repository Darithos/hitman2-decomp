// ZIKLNKOBJ vtable slot 189 -- 0x00470EF0 -- ask the helper object at this+0x6C (0x00613B70); when it answers "no" (AL == 0) fall back to 0x0047BD50.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf189(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = the result of the LAST call made, see below
//
// r = 0x00613B70(ECX = this->0x6C, /*first = top*/ this, a1, a2);              // __thiscall, RET 0xC
// if (AL(r) != 0) return r;                                                    // only AL is tested; the full EAX stays as the callee left it
// return 0x0047BD50(ECX = this, a1, a2);                                       // __thiscall, RET 8 (the real callee copies two 3-dword records into the buffers a1 and a2)
//
// EAX AT THE RET: the result of whichever call was last. The caller's EAX is NOT the entry EAX of either callee in any way that matters: 0x00613B70 starts with `mov eax,[esp+4]` and
// 0x0047BD50 with `mov eax,[ecx+8]` (complete overwrites before any branch), so plain calls reproduce the original's EAX including bits 8..31.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf189.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf189(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x00613B70, rdp(self, 0x6C), static_cast<const void*>(self), a1, a2);
    if ((r & 0xFFu) != 0) return r;
    return h2::callThis<uint32_t>(0x0047BD50, self, a1, a2);
}

} // namespace h2::impl
