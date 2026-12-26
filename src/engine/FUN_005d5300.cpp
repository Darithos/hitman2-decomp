// FUN_005d5300 -- 0x005D5300 -- vtable method (slot at 0x00661008): return the word global 0x006C69B0.
//
//   uint32_t __thiscall FUN_005d5300(void* this);                    // plain RET, no stack argument; ECX unused
//
//   mov ax,[0x006C69B0] ; ret
// EAX AT THE RET: only AX is written (`mov ax,word ptr [...]`), so EAX = (caller's EAX & 0xFFFF0000) | ax: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Global 0x006C69B0 (.data, word, read once) is read through h2::g<uint16_t>.
// Verified in the function lab (tests/lab/FUN_005d5300.cpp; EaxThunk, the global declared as a 2-byte fixture). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5300(void* /*ecx*/, uint32_t entryEax) {
    return (entryEax & 0xFFFF0000u) | h2::g<uint16_t>(0x006C69B0);
}

} // namespace h2::impl
