// FUN_005dd250 -- 0x005DD250 -- "is the iterator at or past the end": this+0 = owner, this+4 = position; the result is `position >= [owner+8]` (unsigned).
//
//   bool-in-AL __thiscall FUN_005dd250(void* this);              // plain RET, no stack argument (the only caller, 0x005D6E89: `mov ecx,ebx ; call ; test al,al`)
//
//   eax = [this] ; edx = [eax+8] ; ecx = [this+4] ; cmp ecx,edx ; sbb al,al ; inc al ;      // AL = (position < [owner+8]) ? 0 : 1
// EAX AT THE RET (R1): only AL is written by the last two instructions, EAX bits 8..31 are the owner pointer loaded by `mov eax,[ecx]`: return (owner & 0xFFFFFF00) | AL
// (no entryEax: the pointer overwrites EAX whatever the caller had). Verified in the function lab (tests/lab/FUN_005dd250.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd250(void* self, void* /*edx*/) {
    const uint32_t owner = h2::rd<uint32_t>(self, 0);
    const uint32_t end = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(owner)), 8);
    const uint32_t pos = h2::rd<uint32_t>(self, 4);
    const uint32_t al = (pos < end) ? 0u : 1u;
    return (owner & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
