// CSniperAim_Command -- 0x00502350 -- CSniperAim::Command(command word, value): when the low word of the first argument equals the word at this+0x83, store (value != 0) in the byte
// this+0x72. Always returns 0. Only a vtable data reference (0x00656904): the convention comes from the asm (`ecx` = this read first, two stack arguments, `ret 8`).
//
//   uint32_t __thiscall CSniperAim_Command(void* this, uint32_t command, uint32_t value);   // RET 8; EAX = 0 on every path (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)command == *(uint16_t*)(this+0x83)) *(uint8_t*)(this+0x72) = (value != 0);      // `mov ax,[esp+4] ; cmp ax,[ecx+0x83]` : 16-bit compare only
//   return 0;
//
// Verified in the function lab (tests/lab/CSniperAim_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CSniperAim_Command(void* self, void* /*edx*/, uint32_t command, uint32_t value) {
    if (static_cast<uint16_t>(command) == h2::rd<uint16_t>(self, 0x83)) h2::wr<uint8_t>(self, 0x72, value != 0u ? 1u : 0u);
    return 0u;
}

} // namespace h2::impl
