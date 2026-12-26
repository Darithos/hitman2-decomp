// ZWINDOWS_vf193 -- 0x004BE1C0 -- returns the low byte of the stack argument, zero-extended (this is not used).
//
//   uint32_t __thiscall ZWINDOWS_vf193(void* this, uint8_t v);   // RET 4
//
// EAX at the RET: the whole EAX is written (`movzx eax,byte ptr [esp+4]`): the low byte of the argument dword, upper 24 bits 0 (the upper argument bytes are not read).
// Verified in the function lab (tests/lab/ZWINDOWS_vf193.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf193(void* /*self*/, void* /*edx*/, uint32_t v) {
    return v & 0xFFu;
}

} // namespace h2::impl
