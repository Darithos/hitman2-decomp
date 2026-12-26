// ZLNKWHANDS vtable slot 318 -- 0x00484910 -- store a bool as the byte at +0x3DC (1 when the low byte of the argument is non-zero, else 0).
//
//   uint32_t __thiscall ZLNKWHANDS_vf318(ZLNKWHANDS* this, bool flag);       // RET 4; RETURNS EAX (callers read it): (caller's EAX & 0xFFFFFF00) | (flag & 0xFF)
//
// (It was `void` until 2026-10-11.)
// EAX AT THE RET (ENTRY-EAX): the only write to EAX is `mov al,[esp+4]` (the argument's low byte, NOT normalised to 0/1; `test al,al` does not change it), on both
// paths. Bits 8..31 are the CALLER's EAX unchanged: `entryEax` is the caller's EAX (the hook stub copies it into EDX for functions whose 2nd parameter is named so).
// this->0x3DC = (flag & 0xFF) ? 1 : 0;
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf318.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf318(void* self, uint32_t entryEax, uint32_t flag) {
    wr<uint8_t>(self, 0x3DC, (flag & 0xFF) ? 1 : 0);
    return (entryEax & 0xFFFFFF00u) | (flag & 0xFFu);                       // MOV AL,[ESP+4] on both paths
}

} // namespace h2::impl
