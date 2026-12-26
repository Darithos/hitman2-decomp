// ZGATE::vf134 -- 0x0043B510 -- mov eax,[ecx+0x49]; ret: returns the unaligned dword at this+0x49 (all of EAX is written).
//
//   uint32_t __thiscall ZGATE_vf134(ZGATE* this);   // RET; returns the UNALIGNED dword this+0x49
//
// EAX = dword[this+0x49].
// Verified in the function lab (tests/lab/ZGATE_vf134.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf134(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x49);
}

} // namespace h2::impl
