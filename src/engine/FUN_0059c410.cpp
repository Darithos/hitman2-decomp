
// FUN_0059c410 -- 0x0059C410 -- timeslicing.h: sets three 16-bit vectors / fields of this from a 3-word source: this+0x18..0x1C and this+0xC..0x10 receive the words p[0], p[1], p[2];
// this+0x16 = low word of a2; this+0x12 = a3 (dword); this+0x1F = low byte of a3. Memory is read and written in the original's order (p may overlap this).
//
//   uint32_t __thiscall FUN_0059c410(void* this, const uint16_t* p, uint32_t a2, uint32_t a3);   // RET 12
//   EAX AT THE RET: `mov eax,[esp+4]` (p) followed by `mov ax,word [eax+4]` and `mov ax,word [esp+8]` (partial writes): EAX = (p & 0xFFFF0000) | (a2 & 0xFFFF). Computed from the arguments,
//   no entry EAX involved.
// Verified in the function lab (tests/lab/FUN_0059c410.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c410(void* self, void* /*edx*/, void* p, uint32_t a2, uint32_t a3) {
    h2::wr<uint16_t>(self, 0x18, h2::rd<uint16_t>(p, 0));
    h2::wr<uint16_t>(self, 0x1A, h2::rd<uint16_t>(p, 2));
    h2::wr<uint16_t>(self, 0x1C, h2::rd<uint16_t>(p, 4));
    h2::wr<uint16_t>(self, 0x0C, h2::rd<uint16_t>(p, 0));
    h2::wr<uint16_t>(self, 0x0E, h2::rd<uint16_t>(p, 2));
    h2::wr<uint16_t>(self, 0x10, h2::rd<uint16_t>(p, 4));
    h2::wr<uint16_t>(self, 0x16, static_cast<uint16_t>(a2));
    h2::wr<uint32_t>(self, 0x12, a3);
    h2::wr<uint8_t>(self, 0x1F, static_cast<uint8_t>(a3));
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)) & 0xFFFF0000u) | (a2 & 0xFFFFu);
}

} // namespace h2::impl
