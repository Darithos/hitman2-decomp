// ZGEOM::vf093 -- 0x00410210 -- xor al,al; ret 12: clears only AL (NOT `xor eax,eax`), EAX bits 8..31 are the CALLER's EAX on entry (hence `entryEax`). Three stack dwords are popped, never read.
//
//   uint32_t __thiscall ZGEOM_vf093(ZGEOM* this, uint32_t a, uint32_t b, uint32_t c);   // RET 12 (three stack dwords, never read); AL = 0 only
//
// EAX = entry EAX & 0xFFFFFF00.  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZGEOM_vf093.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf093(void* self, uint32_t entryEax, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
