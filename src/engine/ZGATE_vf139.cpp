// ZGATE::vf139 -- 0x0043A690 -- lea eax,[ecx+0x19]; ret: address of an embedded member at this+0x19 (no memory access, the 32-bit sum wraps).
//
//   void* __thiscall ZGATE_vf139(ZGATE* this);   // RET; returns this+0x19
//
// EAX = this + 0x19 (full 32-bit, wraps).
// Verified in the function lab (tests/lab/ZGATE_vf139.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGATE_vf139(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x19;
}

} // namespace h2::impl
