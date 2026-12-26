// ZGATE::vf136 -- 0x0043A660 -- mov al,[esp+4]; mov [ecx+0x57],al; ret 4: stores the LOW BYTE of the stack argument at this+0x57 (a byte store) and leaves it in AL; EAX bits 8..31 are the
//
//   uint32_t __thiscall ZGATE_vf136(ZGATE* this, uint32_t value);   // RET 4; AL = low byte of value
//
// CALLER's EAX on entry (hence `entryEax`).
// EAX = (entry EAX & 0xFFFFFF00) | (arg & 0xFF).  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZGATE_vf136.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf136(void* self, uint32_t entryEax, uint32_t value) {
    wr<uint8_t>(self, 0x57, static_cast<uint8_t>(value));
    return (entryEax & 0xFFFFFF00u) | (value & 0xFFu);
}

} // namespace h2::impl
