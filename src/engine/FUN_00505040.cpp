// FUN_00505040 -- 0x00505040 -- set the byte flag at this+0x18 to 1 (`mov byte ptr [ecx+0x18],1 ; ret`). Called twice from ZPianoWirePart's ClassCommand (0x0050506B and 0x00505082:
// `mov ecx,..; call 0x00505040; xor eax,eax; ret 8`, EAX not read after the call).
//
//   uint32_t __thiscall FUN_00505040(void* this);          // plain RET, no stack argument; EAX = the CALLER's EAX (never written)
//
//   *(uint8_t*)(this + 0x18) = 1;
//
// EAX: the original never writes EAX, so the caller's EAX comes back: `entryEax` (the hook stub copies it into EDX; EDX is not an input here), returned unchanged.
// Verified in the function lab (tests/lab/FUN_00505040.cpp, original entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00505040(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x18, 1u);
    return entryEax;
}

} // namespace h2::impl
