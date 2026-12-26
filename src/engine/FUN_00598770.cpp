// FUN_00598770 -- 0x00598770 -- constructor of the 0x2C-byte CMoveAlongPath speed/turn sub-struct (member at +0x21 of the path object): zero 11 dwords, then 0x005988F0(0.0f).
//
//   uint32_t __thiscall FUN_00598770(void* this);          // plain RET; EAX = this
//
//   xor eax,eax ; push esi ; mov esi,ecx ; push eax(0) ; [esi+0 .. esi+0x28] = 0 (eleven dwords) ; call 0x005988F0 (thiscall, ONE stack argument 0, RET 4) ; mov eax,esi ; pop esi ; ret
//
// Verified in the function lab (tests/lab/FUN_00598770.cpp, 0x005988F0 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598770(void* self, void* /*edx*/) {
    for (uintptr_t off = 0; off <= 0x28; off += 4) h2::wr<uint32_t>(self, off, 0u);
    h2::callThis<uint32_t>(0x005988F0, self, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
