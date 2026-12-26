// FUN_00457c00 -- 0x00457C00 -- store the ZMovementBase vtable pointer: `mov dword ptr [ecx], 0x00646628 ; ret`.
//
//   uint32_t __thiscall FUN_00457c00(void* this);        // plain RET, no stack argument (jmp target of 0x00458796 / 0x00458466, called from ~ZMovementBase)
//
//   [this] = 0x00646628 ;
//
// EAX AT THE RET: EAX is never written, so the CALLER's EAX comes back: `entryEax` (the hook stub copies the caller's EAX into EDX), returned unchanged in full.
// Verified in the function lab (tests/lab/FUN_00457c00.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00457c00(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x00646628u);
    return entryEax;
}

} // namespace h2::impl
