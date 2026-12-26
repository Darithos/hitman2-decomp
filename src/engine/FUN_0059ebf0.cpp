// FUN_0059ebf0 -- 0x0059EBF0 -- 16-bit table getter: return the index itself, or a word from a 4-byte-stride table at this+0x99 (timeslicing.h).
//
//   uint32_t __thiscall FUN_0059ebf0(void* this, uint16_t index, uint8_t mode);      // RET 8; NOT a destructor (the `test byte [esp+8],1` is the mode flag)
//   (caller 0x0059D073: `push ecx ; mov ecx,ebx ; push edx ; call`, result tested as AX)
//
//   if (!(mode & 1)) return AX = index ;                                   // AX = word [esp+4]
//   return AX = word [this + 0x99 + 4 * (index & 0xFFFF)] ;                // after `movzx eax,word [esp+4]`
// EAX AT THE RET: only AX is written. Path 1 (mode bit 0 clear) leaves the CALLER's EAX bits 16..31 (`mov ax,[esp+4]`): entryEax. Path 2 starts with MOVZX EAX, so
// bits 16..31 are 0. The stack arguments are read as WORD / BYTE (the upper bytes of the stack slots are ignored).
// Verified in the function lab (tests/lab/FUN_0059ebf0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059ebf0(void* self, uint32_t entryEax, uint32_t index, uint32_t mode) {
    const uint16_t idx = static_cast<uint16_t>(index);
    if ((mode & 1u) == 0) return (entryEax & 0xFFFF0000u) | idx;
    return h2::rd<uint16_t>(self, 0x99u + 4u * static_cast<uint32_t>(idx));
}

} // namespace h2::impl
