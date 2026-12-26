// CLevelControl63_GetCharacterType -- 0x00501890 -- CLevelControl63::GetCharacterType(unsigned id) const: 0 when id equals the dword this+0x275 (the operation patient id read by Init), else 2.
// Only a vtable data reference (0x00656780): the convention comes from the asm (`mov esi,[ecx+0x275]` = this read first, one stack argument, `ret 4`).
//
//   uint32_t __thiscall CLevelControl63_GetCharacterType(void* this, uint32_t id);    // RET 4; EAX = 0 or 2 (`xor eax,eax ; setz al ; dec eax ; and eax,2`, all of EAX)
//
//   return (id == *(uint32_t*)(this+0x275)) ? 0 : 2;
//
// Verified in the function lab (tests/lab/CLevelControl63_GetCharacterType.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl63_GetCharacterType(void* self, void* /*edx*/, uint32_t id) {
    return (id == h2::rd<uint32_t>(self, 0x275)) ? 0u : 2u;
}

} // namespace h2::impl
