// FUN_004d6010 -- 0x004D6010 -- hm2lights object command handler (slot 13 of the vtable 0x006534F8 that the constructor code stores into [this] at 0x004D672B): the low word of the first
// argument is compared with the word at +0x77 (switch on) and the word at +0x79 (switch off); a match stores 1 / 0 as the byte at +0x83 and sets / clears flag 0x10 through a virtual
// method. Returns 0.
//
//   uint32_t __thiscall FUN_004d6010(void* this, uint32_t cmd, uint32_t a2 /*unused*/);   // RET 8; EAX = 0 (`xor eax,eax` before both returns, all of EAX)
//
//   if ((uint16_t)cmd == *(uint16_t*)(this+0x77)) { *(uint8_t*)(this+0x83) = 1; this->vf22(0x10); return 0; }          // call [vt+0x58]: slot 0x58/4 = 22, one stack argument
//   if ((uint16_t)cmd == *(uint16_t*)(this+0x79)) { *(uint8_t*)(this+0x83) = 0; this->vf23(0x10, 0); }                // call [vt+0x5C]: slot 23, two stack arguments (0x10, 0)
//   return 0;
//
// Slots are relative to the vtable 0x006534F8 that the constructor code (0x004D672B) stores into [this]; the slot targets are 0x0042C2B0 (RET 4) and 0x0042C3A0 (RET 8) there. The vtable
// pointer is read before the byte store (`mov eax,[ecx]` first). The results of both virtual calls are dead. Callers: vtable slot only.
// Verified in the function lab (tests/lab/FUN_004d6010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d6010(void* self, void* /*edx*/, uint32_t cmd, uint32_t /*a2*/) {
    const uint16_t w = static_cast<uint16_t>(cmd);
    if (w == h2::rd<uint16_t>(self, 0x77)) {
        h2::wr<uint8_t>(self, 0x83, 1u);
        h2::vcall<uint32_t>(self, 22, 0x10u);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x79)) {
        h2::wr<uint8_t>(self, 0x83, 0u);
        h2::vcall<uint32_t>(self, 23, 0x10u, 0u);
    }
    return 0u;
}

} // namespace h2::impl
