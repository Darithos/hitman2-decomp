// FUN_005626d0 -- 0x005626D0 -- byte setter (zonscreendisplay.cpp; callers FrameUpdate 0x005368D6 / 0x00536F5C ..., FUN_0053BFE0 0x0053C02A: `push edx(0/1) ; call`, ECX = [esi+0xC28]): store the low byte of the stack argument at this+0x602.
//
//   uint32_t __thiscall FUN_005626d0(void* this, uint32_t value);     // RET 4; EAX = the CALLER's EAX with only AL replaced by the low byte of `value`
//
//   mov al,[esp+4] ; mov [ecx+0x602],al ; ret 4
//
// EAX AT THE RET: the only write is `mov al,..`, so bits 8..31 are the caller's EAX on entry: `entryEax` (the hook stub copies the caller's EAX into EDX for the functions whose second
// parameter is named `entryEax`). Only the low byte of the argument is read (the callers push a bool/byte widened to a dword).
// Verified in the function lab (tests/lab/FUN_005626d0.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005626d0(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t al = static_cast<uint8_t>(value);
    h2::wr<uint8_t>(self, 0x602, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
