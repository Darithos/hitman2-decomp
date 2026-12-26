// FUN_005dd960 -- 0x005DD960 -- store a word at this+4 of a script value (the low 16 bits of the argument).
//
//   uint32_t __thiscall FUN_005dd960(void* this, uint32_t v);      // RET 4 (the only caller, 0x005DB914: `xor edx,edx ; mov dx,[eax] ; push edx ; call`)
//
//   [this+4 (word)] = (uint16_t)v ;
// EAX AT THE RET (R1): only AX is written (`mov ax,[esp+4]`), so EAX = (caller's EAX & 0xFFFF0000) | (v & 0xFFFF): `entryEax` is the second parameter (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005dd960.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd960(void* self, uint32_t entryEax, uint32_t v) {
    const uint16_t ax = static_cast<uint16_t>(v);
    h2::wr<uint16_t>(self, 4, ax);
    return (entryEax & 0xFFFF0000u) | ax;
}

} // namespace h2::impl
