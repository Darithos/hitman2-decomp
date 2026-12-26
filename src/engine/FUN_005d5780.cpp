// FUN_005d5780 -- 0x005D5780 -- store the vtable pointer 0x006610E0 into this (a base-class constructor/destructor step: called from two unwind funclets, 0x006388BE and 0x006393F3).
//
//   uint32_t __thiscall FUN_005d5780(void* this);                    // plain RET, no stack argument
//
//   [this] = 0x006610E0 ; ret
// EAX AT THE RET: never written, so the function returns the CALLER's EAX unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005d5780.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5780(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x006610E0u);
    return entryEax;
}

} // namespace h2::impl
