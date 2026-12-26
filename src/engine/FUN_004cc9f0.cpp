// FUN_004cc9f0 -- 0x004CC9F0 -- (vtable 0x00652C74 slot 8: 0x652C74 + 0x20 = 0x00652C94) call 0x004CC9E0(this, arg2) and report success: only AL is set to 1.
//
//   uint32_t __thiscall FUN_004cc9f0(void* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = (result of 0x004CC9E0 & 0xFFFFFF00) | 1
//
//   r = 0x004CC9E0(this, a2);          // __thiscall, RET 4, ECX = this; a1 is not used (`mov eax,[esp+8]` is the SECOND argument)
//   return (r & 0xFFFFFF00) | 1;       // `mov al,1`
//
// Callee-EAX: 0x004CC9E0 writes EAX before it returns (`mov eax,[ecx]`, then the slot result), it never returns the caller's EAX, so no preload is needed.
// Verified in the function lab (tests/lab/FUN_004cc9f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cc9f0(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x004CC9E0, self, a2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
