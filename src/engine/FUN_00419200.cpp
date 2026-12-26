// FUN_00419200 -- 0x00419200 -- set the byte flag at this+0x1FAC to 1 (census r1225 row; a vtable slot only: the dword 0x0063BFA4 inside the table the prep
// lists, 0x0063BEC0; no direct caller).
//
//   uint32_t __thiscall FUN_00419200(void* this);     // plain RET, no stack argument; EAX is NOT written: the caller's EAX comes back
//
//   *(uint8_t*)(this+0x1FAC) = 1;
//
// Convention from the bytes: reads ECX first (`mov byte ptr [ecx+0x1fac],1`), plain RET, no stack read: __thiscall without stack arguments.
// EAX: never written, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and it is returned unchanged.
// Verified in the function lab (tests/lab/FUN_00419200.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00419200(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x1FAC, 1);
    return entryEax;
}

} // namespace h2::impl
