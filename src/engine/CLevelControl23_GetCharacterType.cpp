// CLevelControl23_GetCharacterType -- 0x004FB930 -- CLevelControl23::GetCharacterType(unsigned int id) const (vtable slot, data ref 0x006555C0): classify a character id against three ids
// stored in the object: this+0x265 -> 0, this+0x269 -> 1, this+0x26D -> 1, anything else -> 2 (a CLevelControl::ECharacterType value).
//
//   uint32_t __thiscall CLevelControl23_GetCharacterType(void* this, uint32_t id);     // RET 4; EAX = 0, 1 or 2, always written in full (`xor eax,eax` / `mov eax,1` / `mov eax,2`)
//
//   if (id == [this+0x265]) return 0;
//   if (id == [this+0x269]) return 1;           // the three dwords are unaligned reads
//   return (id == [this+0x26D]) ? 1 : 2;        // `cmp` then `mov eax,2` (does not touch flags) ; `jnz` -> `ret`, else `mov eax,1`
//
// The PS2 twin (CLevelControl23::GetCharacterType, this+0x284/0x288/0x28C) has the same shape: 0 / 2 or 1. No direct caller (vtable slot only): the convention comes from the asm.
// Verified in the function lab (tests/lab/CLevelControl23_GetCharacterType.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl23_GetCharacterType(void* self, void* /*edx*/, uint32_t id) {
    if (id == h2::rd<uint32_t>(self, 0x265)) return 0u;
    if (id == h2::rd<uint32_t>(self, 0x269)) return 1u;
    return (id == h2::rd<uint32_t>(self, 0x26D)) ? 1u : 2u;
}

} // namespace h2::impl
