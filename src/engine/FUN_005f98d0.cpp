// FUN_005f98d0 -- 0x005F98D0 -- destructor body of a sound class: set the vtable pointer to 0x006621D8.
//
//   uint32_t __thiscall FUN_005f98d0(void* this);    // plain RET, no stack argument (callers 0x005F98B3 (the scalar deleting destructor) and 0x005ECC46)
//
//   this[0] = 0x006621D8;
//
// EAX: never written, so the CALLER's EAX comes back unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005f98d0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f98d0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x006621D8u);
    return entryEax;
}

} // namespace h2::impl
