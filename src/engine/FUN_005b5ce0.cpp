// FUN_005b5ce0 -- 0x005B5CE0 -- destructor body: reset the vtable pointer to 0x0065F3E0 (the class whose scalar deleting destructor is FUN_005b5cf0).
//
//   uint32_t __thiscall FUN_005b5ce0(void* this);                    // plain RET, no stack argument
//
//   [this] = 0x0065F3E0;
//
// Callers: two SEH unwind handlers (0x0063836E, 0x00638393: `mov ecx,...; call`, nothing pushed, EAX unused there).
// EAX AT THE RET: never written (`mov [ecx],imm; ret`), so the CALLER's EAX comes back unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005b5ce0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b5ce0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065F3E0u);
    return entryEax;
}

} // namespace h2::impl
