// ZGEOM::vf123 -- 0x0043E850 -- or eax,-1; ret 4: sets ALL of EAX to 0xFFFFFFFF. One stack dword is popped, never read.
//
//   uint32_t __thiscall ZGEOM_vf123(ZGEOM* this, uint32_t a);   // RET 4 (the stack dword is never read); returns -1
//
// EAX = 0xFFFFFFFF.
// Verified in the function lab (tests/lab/ZGEOM_vf123.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf123(void* self, void* /*edx*/, uint32_t /*a*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
