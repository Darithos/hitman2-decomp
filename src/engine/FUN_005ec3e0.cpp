// FUN_005ec3e0 -- 0x005EC3E0 -- byte getter: return the byte at this+0x485C in AL.
//
//   uint32_t __thiscall FUN_005ec3e0(void* this);                   // plain RET, no stack argument; vtable data references only (0x00661538, 0x00661928)
//
//   mov al,[ecx+0x485C] ; ret
// EAX AT THE RET: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | byte: `entryEax` (the hook stub passes the caller's EAX in EDX).
// No direct caller (vtable slots only): the convention is decided from the asm (ECX read, plain RET).
// Verified in the function lab (tests/lab/FUN_005ec3e0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec3e0(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0x485C);
}

} // namespace h2::impl
