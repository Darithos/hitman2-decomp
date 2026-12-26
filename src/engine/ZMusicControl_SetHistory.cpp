// ZMusicControl::SetHistory -- 0x004AA1C0 -- shift the history dword: previous = current, current = the argument.
//
//   uint32_t __thiscall ZMusicControl_SetHistory(ZMusicControl* this, uint32_t value);   // RET 4 (vtable reference 0x0064D9C4); EAX = the OLD value of [this+0x1F9]
//
//   eax = [this+0x1F9] ; [this+0x1F5] = eax ; [this+0x1F9] = value ; return eax ;   // `mov eax,[ecx+0x1f9] ... ret 4`: EAX is the loaded dword, never overwritten
// The dwords are unaligned (+0x1F5 / +0x1F9) and do not overlap. Verified in the function lab (tests/lab/ZMusicControl_SetHistory.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMusicControl_SetHistory(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x1F9);
    h2::wr<uint32_t>(self, 0x1F5, old);
    h2::wr<uint32_t>(self, 0x1F9, value);
    return old;
}

} // namespace h2::impl
