// ZLoadGame_CheckMark -- 0x005F12F0 -- ZItemTemplate::CheckMark(uint param): always true (the original is `mov al,1 ; ret 4`; neither `this` nor the argument is read).
//
//   uint32_t __thiscall ZLoadGame_CheckMark(void* this, uint32_t param);       // RET 4; only AL is defined (= 1), EAX bits 8..31 = the CALLER's EAX on entry
//
// EAX at the RET: mov al,1 only -> (entryEax & 0xFFFFFF00) | 1. Hence `uint32_t entryEax` as second parameter (the hook stub copies the caller's EAX
// into EDX). The stack argument is popped (RET 4) although never read.
// Verified in the function lab (tests/lab/ZLoadGame_CheckMark.cpp): full EAX, ESP balance of RET 4. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_CheckMark(void* /*self*/, uint32_t entryEax, uint32_t /*param*/) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
