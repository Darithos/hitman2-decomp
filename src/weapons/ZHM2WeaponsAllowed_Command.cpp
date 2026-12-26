// ZHM2WeaponsAllowed_Command -- 0x004D6B80 -- ZHM2WeaponsAllowed command handler (slot 13 of the vtable 0x00653580 that the constructor code stores into [this] at 0x004D6A17): when the low
// word of the first argument equals the global word at 0x006AE89C, store the dword at +0x72 through the pointer given as the second argument. Always returns 0.
//
//   uint32_t __thiscall ZHM2WeaponsAllowed_Command(void* this, uint32_t cmd, uint32_t* out);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)cmd == g_word[0x006AE89C]) *out = *(uint32_t*)(this+0x72);       // ECX is read only on this path (the function is thiscall: callers load it)
//   return 0;
//
// `mov ax,[esp+4]` reads only the low word of the stack slot. The load of [this+0x72] happens before the store (they may alias only through the caller's choice of `out`). The global word is
// read once, with the compare. PS2 twin: ZHM2WeaponsAllowed::Command. Callers: vtable slot only (no direct caller).
// Verified in the function lab (tests/lab/ZHM2WeaponsAllowed_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2WeaponsAllowed_Command(void* self, void* /*edx*/, uint32_t cmd, void* out) {
    if (static_cast<uint16_t>(cmd) == h2::g<uint16_t>(0x006AE89C)) {
        const uint32_t v = h2::rd<uint32_t>(self, 0x72);
        h2::wr<uint32_t>(out, 0, v);
    }
    return 0u;
}

} // namespace h2::impl
