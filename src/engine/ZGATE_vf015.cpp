// ZGATE::vf015 -- 0x0043A880 -- mov eax,2; ret: sets ALL of EAX to 2.
//
//   uint32_t __thiscall ZGATE_vf015(ZGATE* this);   // RET; returns 2
//
// EAX = 2 (full 32 bits).
// Verified in the function lab (tests/lab/ZGATE_vf015.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf015(void* self, void* /*edx*/) {
    return 2u;
}

} // namespace h2::impl
