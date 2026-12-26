// FUN_005fabc0 -- 0x005FABC0 -- byte getter: return the byte at this+0x49 in AL (called from FUN_005fa560 at 0x005FA58A, which only tests AL).
//
//   uint32_t __thiscall FUN_005fabc0(void* this);                   // plain RET, no stack argument
//
//   al = [this+0x49] ; return al ;
// EAX AT THE RET: only AL is written (`mov al,[ecx+0x49]`), so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005fabc0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fabc0(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0x49);
}

} // namespace h2::impl
