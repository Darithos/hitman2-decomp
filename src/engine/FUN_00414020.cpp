// FUN_00414020 -- 0x00414020 -- vtable slot 4 (0x0063BD88) of the class at vtable 0x0063BD78: clear the byte flag at this+0x7B4 (the twin of FUN_00414010).
//
//   uint32_t __thiscall FUN_00414020(void* this);          // RET (no stack argument); EAX = the CALLER's EAX, never written
//
// EAX AT THE RET: never written, so the caller's EAX comes back: `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_00414020.cpp), full EAX against a random entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00414020(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x7B4, 0);
    return entryEax;
}

} // namespace h2::impl
