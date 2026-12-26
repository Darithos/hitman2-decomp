// FUN_005f97b0 -- 0x005F97B0 -- destructor body of the base sound class: reset the vtable pointer to 0x0066219C.
//
//   uint32_t __thiscall FUN_005f97b0(void* this);    // plain RET, no stack argument (callers 0x005F9793 (the scalar deleting destructor) and the tail jump of 0x005F9820)
//
//   this[0] = 0x0066219C;
//
// EAX: never written, so the CALLER's EAX comes back unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005f97b0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f97b0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0066219Cu);
    return entryEax;
}

} // namespace h2::impl
