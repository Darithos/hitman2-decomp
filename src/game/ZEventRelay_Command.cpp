// ZEventRelay_Command -- 0x004D4E60 -- ZEventRelay command handler (slot 13 of the vtable 0x00653360 that the constructor code stores into [this] at 0x004D581B): when the low word of the
// first argument equals the word at +0x72, relay the second argument through ZEventRelay::RelayMessage (0x004D4E80). Always returns 0.
//
//   uint32_t __thiscall ZEventRelay_Command(void* this, uint32_t cmd, void* msg);   // RET 8; EAX = 0 (`xor eax,eax` on every path, all of EAX)
//
//   if ((uint16_t)cmd == *(uint16_t*)(this+0x72)) 0x004D4E80(this, msg);    // __thiscall, one stack argument (RET 4); ECX = this; its result is dead
//   return 0;
//
// `mov ax,[esp+4]` reads only the low word of the stack slot; the high word is ignored. Callers: vtable slot only (no direct caller). Same shape as ZHM2WeaponsAllowed_Command.
// Verified in the function lab (tests/lab/ZEventRelay_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEventRelay_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t msg) {
    if (static_cast<uint16_t>(cmd) == h2::rd<uint16_t>(self, 0x72)) h2::callThis<uint32_t>(0x004D4E80, self, msg);
    return 0u;
}

} // namespace h2::impl
