// FUN_004d5cf0 -- 0x004D5CF0 -- hm2lights object command handler (slot 13 of the vtable 0x006533E8 that the constructor code stores into [this] at 0x004D5BFF): the low word of the first
// argument is compared with the word at +0x77 (switch on) and the word at +0x79 (switch off); a match stores 1 / 0 as the byte at +0x76 and applies it through 0x004D5D30. Returns 0.
//
//   uint32_t __thiscall FUN_004d5cf0(void* this, uint32_t cmd, uint32_t a2 /*unused*/);   // RET 8; EAX = 0 (`xor eax,eax` before both returns, all of EAX)
//
//   if ((uint16_t)cmd == *(uint16_t*)(this+0x77)) { *(uint8_t*)(this+0x76) = 1; 0x004D5D30(this, 1); return 0; }
//   if ((uint16_t)cmd == *(uint16_t*)(this+0x79)) { *(uint8_t*)(this+0x76) = 0; 0x004D5D30(this, 0); }
//   return 0;
//
// 0x004D5D30: __thiscall, one stack argument (RET 4); its result is dead. The offsets +0x76..+0x7A are packed (odd). The first match wins when both words are equal.
// `mov ax,[esp+4]` reads only the low word of the stack slot. Callers: vtable slot only.
// Verified in the function lab (tests/lab/FUN_004d5cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d5cf0(void* self, void* /*edx*/, uint32_t cmd, uint32_t /*a2*/) {
    const uint16_t w = static_cast<uint16_t>(cmd);
    if (w == h2::rd<uint16_t>(self, 0x77)) {
        h2::wr<uint8_t>(self, 0x76, 1u);
        h2::callThis<uint32_t>(0x004D5D30, self, 1u);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x79)) {
        h2::wr<uint8_t>(self, 0x76, 0u);
        h2::callThis<uint32_t>(0x004D5D30, self, 0u);
    }
    return 0u;
}

} // namespace h2::impl
