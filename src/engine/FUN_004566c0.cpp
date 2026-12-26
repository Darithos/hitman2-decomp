// FUN_004566c0 -- 0x004566C0 -- install a vtable pointer: [this] = 0x006465A4.
//
//   uint32_t __thiscall FUN_004566c0(void* this);        // plain RET, no stack argument; EAX = the CALLER's EAX, untouched (entryEax)
//
//   mov dword ptr [ecx],0x6465A4 ; ret
// Convention from the asm and the two references (0x004566D3 in ZTreeGroup_vf224: `push esi ; mov esi,ecx ; call 0x4566C0 ; test byte ptr [esp+8],1`, ECX = this, nothing pushed;
// 0x0062D2D3 in the unwind handler: `lea ecx,[ebp-0x24]`/`jmp 0x4566C0`): __thiscall, no stack arguments.
// EAX AT THE RET: the function never writes EAX, so the caller's EAX comes back unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_004566c0.cpp; the original is entered through lab::EaxThunk with a random EAX, all 32 bits compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004566c0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0x006465A4u);
    return entryEax;
}

} // namespace h2::impl
