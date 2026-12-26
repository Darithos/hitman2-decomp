// FUN_005c0060 -- 0x005C0060 -- decode the command byte at *this: 0xFF stays 0xFF, anything else is masked to its low 6 bits.
//
//   uint32_t __thiscall FUN_005c0060(const uint8_t* this);        // plain RET, no stack argument; EAX = see below (callers: `call ; movzx eax,al`, only AL is used)
//
//   b = this[0];
//   if (b == 0xFF) return (callerEAX & 0xFFFFFF00) | 0xFF;        // `mov al,[ecx] ; cmp al,0xff ; jnz ; or al,al ; ret`: only AL is written, bits 8..31 are the caller's
//   return b & 0x3F;                                              // `and eax,0x3f`: the whole EAX is masked, so bits 8..31 are 0 whatever the caller's EAX was
//
// EAX AT THE RET: the 0xFF path defines only AL, so it needs the caller's EAX: second parameter `entryEax` (the hook stub copies it into EDX). (`or al,al` only sets flags; the callers go on with `movzx eax,al`.)
// Convention from the asm (ECX read first, plain RET) and the callers (Goto 0x005BFE1C / 0x005BFE61 / 0x005BFEF3: nothing pushed): __thiscall, no stack arguments.
// Verified in the function lab (tests/lab/FUN_005c0060.cpp): full EAX compared (lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c0060(void* self, uint32_t entryEax) {
    const uint32_t b = h2::rd<uint8_t>(self, 0);
    if (b == 0xFFu) return (entryEax & 0xFFFFFF00u) | 0xFFu;
    return b & 0x3Fu;
}

} // namespace h2::impl
