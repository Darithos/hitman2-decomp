// FUN_004fb170 -- 0x004FB170 -- a vtable method (data ref 0x006553C8, a CLevelControl subclass slot, most likely GetCharacterType): compare its argument with the dword at this+0x271
// (unaligned): equal -> 0, different -> 2.
//
//   uint32_t __thiscall FUN_004fb170(void* this, uint32_t id);     // RET 4; EAX = ((id == [this+0x271]) ? 0 : -1) & 2 = 0 or 2, all of EAX (`xor eax,eax ; setz al ; dec eax ; and eax,2`)
//
//   mov edx,[esp+4] ; push esi ; mov esi,[ecx+0x271] ; xor eax,eax ; cmp edx,esi ; setz al ; pop esi ; dec eax ; and eax,2 ; ret 4
//
// ESI is saved and restored; EDX is only written. EAX is written in full on the only path (no entryEax).
// No direct caller (vtable slot only): the convention comes from the asm (ECX read first, one stack argument, `ret 4`).
// Verified in the function lab (tests/lab/FUN_004fb170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004fb170(void* self, void* /*edx*/, uint32_t id) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x271);
    return (id == v) ? 0u : 2u;
}

} // namespace h2::impl
