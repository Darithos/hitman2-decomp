// FUN_005b6210 -- 0x005B6210 -- destructor body: reset the vtable pointer to 0x0065F480.
//
//   uint32_t __thiscall FUN_005b6210(void* this);                    // plain RET, no stack argument
//
//   [this] = 0x0065F480;
//
// Callers: six SEH unwind handlers (0x006383C3, 0x00638403, 0x00638451, 0x00638474, 0x006384A3, 0x006384C3: `mov ecx,...; call`, nothing pushed, EAX unused there).
// EAX AT THE RET: never written (`mov [ecx],imm; ret`), so the CALLER's EAX comes back unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005b6210.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6210(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065F480u);
    return entryEax;
}

} // namespace h2::impl
