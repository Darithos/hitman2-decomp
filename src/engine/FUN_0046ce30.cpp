// FUN_0046ce30 -- 0x0046CE30 -- initialise a (start, length) range record: this+4 = this+8 = start, this+0xC = start + length, this+0x10 = length, byte this+0x14 = 1.
//   `mov eax,[esp+4] ; mov edx,[esp+8] ; mov [ecx+4],eax ; mov [ecx+8],eax ; add eax,edx ; mov [ecx+0xC],eax ; mov [ecx+0x10],edx ; mov byte [ecx+0x14],1 ; ret 8`
// No direct caller: referenced only from vtables (data refs 0x0064812C, 0x00661124, 0x006611A4); convention from the asm alone (ECX = this, two stack arguments, RET 8).
//
//   uint32_t __thiscall FUN_0046ce30(void* this, uint32_t start, uint32_t length);   // RET 8; EAX = start + length (the ADD result stays in EAX): all of EAX
//
// Verified in the function lab (tests/lab/FUN_0046ce30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046ce30(void* self, void* /*edx*/, uint32_t start, uint32_t length) {
    h2::wr<uint32_t>(self, 4, start);
    h2::wr<uint32_t>(self, 8, start);
    const uint32_t end = start + length;
    h2::wr<uint32_t>(self, 0xC, end);
    h2::wr<uint32_t>(self, 0x10, length);
    h2::wr<uint8_t>(self, 0x14, 1u);
    return end;
}

} // namespace h2::impl
