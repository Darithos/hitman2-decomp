// ZGATE::vf138 -- 0x0043A680 -- mov al,[ecx+0x58]; ret: defines only AL, EAX bits 8..31 are the CALLER's EAX on entry (hence `entryEax`).
//
//   uint32_t __thiscall ZGATE_vf138(ZGATE* this);   // RET; AL = byte this+0x58
//
// EAX = (entry EAX & 0xFFFFFF00) | byte[this+0x58].  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZGATE_vf138.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf138(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x58);
}

} // namespace h2::impl
