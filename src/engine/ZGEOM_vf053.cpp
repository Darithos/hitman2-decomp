// ZGEOM::vf053 -- 0x004070F0 -- xor al,al; ret: clears only AL (NOT `xor eax,eax`), EAX bits 8..31 are the CALLER's EAX on entry (hence `entryEax`).
//
//   uint32_t __thiscall ZGEOM_vf053(ZGEOM* this);   // RET; AL = 0 only
//
// EAX = entry EAX & 0xFFFFFF00.  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZGEOM_vf053.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf053(void* self, uint32_t entryEax) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
