// FUN_005983d0 -- 0x005983D0 -- constructor of the 0x20-byte CMoveAlongPath sub-struct (members at +0x4D and +0x85 of the path object): zero the fields, [this+0xC] = -1.0e38, then 0x00598560.
//
//   uint32_t __thiscall FUN_005983d0(void* this);          // plain RET; EAX = this
//
//   xor eax,eax ; push esi ; mov esi,ecx ; [esi]=[esi+4]=[esi+8]=0 ; [esi+0xC]=0xFE967699 ; [esi+0x10..0x1C]=0 ; call 0x00598560 (thiscall, no stack argument) ; mov eax,esi ; pop esi ; ret
//
// Callee 0x00598560 is the field initialiser (five float stores into +0x24..+0x34); its result is not used (EAX = this).
// Verified in the function lab (tests/lab/FUN_005983d0.cpp, 0x00598560 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005983d0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x0, 0u);
    h2::wr<uint32_t>(self, 0x4, 0u);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint32_t>(self, 0xc, 0xFE967699u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1c, 0u);
    h2::callThis<uint32_t>(0x00598560, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
