// FUN_005626c0 -- 0x005626C0 -- byte getter (zonscreendisplay.cpp; caller Command 0x00535FBF: `mov ecx,[esi+0xC28] ; call ; mov [edi],al`): read the byte at this+0x602.
//
//   uint32_t __thiscall FUN_005626c0(void* this);     // plain RET, no stack argument; EAX = the CALLER's EAX with only AL replaced (see below)
//
//   AL = the byte: `mov al,[ecx+0x602] ; ret`
//
// EAX AT THE RET: the only write is to AL, so bits 8..31 are the caller's EAX on entry: `entryEax` (the hook stub copies the caller's EAX into EDX for the functions whose second
// parameter is named `entryEax`). The convention is read from the asm: ECX is read first and nothing else is read.
// Verified in the function lab (tests/lab/FUN_005626c0.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005626c0(void* self, uint32_t entryEax) {
    const uint32_t al = h2::rd<uint8_t>(self, 0x602);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
