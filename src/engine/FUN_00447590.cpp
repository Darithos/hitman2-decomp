// FUN_00447590 -- 0x00447590 -- getter: return the dword at this+0xE8.
//
//   uint32_t __thiscall FUN_00447590(void* this);        // plain RET, no stack argument; EAX = [this+0xE8] (the full 32 bits)
//
//   mov eax,[ecx+0xE8] ; ret
// Convention from the asm and the only caller (0x0044722C in Draw: `mov ecx,[esp+0x90] ; call 0x447590 ; push eax ; mov ecx,esi ; call [ebx+0x204]`): __thiscall, no stack arguments.
// EAX AT THE RET: the loaded dword (all of EAX is written).
// Verified in the function lab (tests/lab/FUN_00447590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00447590(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xE8);
}

} // namespace h2::impl
