// CGeometryToggle_Command -- 0x004D4AF0 -- CGeometryToggle::Command(unsigned short, void*) (slot 13 of the vtable 0x006531C8 that CGeometryToggle's constructor 0x004D4790 stores into [this]; no
// direct caller): when the command id equals the toggle's message id at this+0x1CA, flip the state byte at this+0x1CC and apply it through vf33.
//
//   uint32_t __thiscall CGeometryToggle_Command(void* this, uint32_t id /* low word used */, void* unused);   // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   if ((uint16_t)id == *(uint16_t*)(this+0x1CA)) {
//       z = ([this+0x1CC] == 0);  [this+0x1CC] = z;                       // `test al,al ; setz al ; mov [ecx+0x1CC],al`
//       this.vf33(EAX_at_the_push);                                       // `call [edx+0x84]` (slot 33 of the stored vtable 0x006531C8, target 0x004D4B20: RET 4), result dead
//   }
//   return 0;
//
// The pushed dword is the function's whole EAX at that point: `mov ax,[esp+4]` writes the low word (id), `mov al,[ecx+0x1CC]` and `setz al` write AL, so EAX = (caller's EAX & 0xFFFF0000) |
// (id & 0xFF00) | z. The callee (0x004D4B20) only reads the low byte of it, but the pushed value is visible to a mock, so the entry EAX is needed: the second parameter is `entryEax` (the hook stub
// passes the caller's EAX in EDX). The EDX loaded for the call (`mov edx,[ecx]`) is read before the byte store, there is no alias between the two offsets.
// Convention from the asm: ECX = this read first, `RET 8`; the second stack argument (`[esp+8]`) is never read.
// Verified in the function lab (tests/lab/CGeometryToggle_Command.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CGeometryToggle_Command(void* self, uint32_t entryEax, uint32_t id, void* /*unused*/) {
    if (static_cast<uint16_t>(id) != h2::rd<uint16_t>(self, 0x1CA)) return 0u;
    const uint8_t cur = h2::rd<uint8_t>(self, 0x1CC);
    const uint32_t z = (cur == 0u) ? 1u : 0u;
    const uint32_t pushed = (entryEax & 0xFFFF0000u) | (id & 0xFF00u) | z;
    h2::wr<uint8_t>(self, 0x1CC, static_cast<uint8_t>(z));
    h2::vcall<uint32_t>(self, 33, pushed);
    return 0u;
}

} // namespace h2::impl
