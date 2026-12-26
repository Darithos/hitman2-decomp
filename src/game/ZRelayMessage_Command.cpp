// ZRelayMessage_Command -- 0x004A1340 -- vtable method of ZRelayMessage: when the command id matches the stored one, forward it through the target object's vf71. Returns 0.
//
//   uint32_t __thiscall ZRelayMessage_Command(void* this, uint32_t id, uint32_t a2);   // RET 8; EAX = 0 (`xor eax,eax` on both paths, all of EAX)
//
//   if ((uint16_t)id == word[this+0x72]) {                                    // `mov cx,[esp+4] ; cmp cx,[eax+0x72]` : only the LOW 16 BITS of the argument are compared
//       target = [this+0x6E];                                                 // read first, together with its vtable (`mov edx,[ecx]`) before the pushes
//       target->vf71(dword[this+0x76], (uint32_t)word[this+0x74], a2);        // `call [edx+0x11C]`: three stack arguments, pushed a2, zero-extended word, dword; the result is dead
//   }
//   return 0;
//
// Convention: only a vtable data slot (0x0064D1F4) refers to it: `mov eax,ecx` / `mov cx,[esp+4]` / `ret 8`, so __thiscall with two stack arguments. The vf71 targets over the 114
// named classes (ZGEOM family) are 0x0043E460 (RET 12: three arguments, matches the three pushes); the result is not used (`xor eax,eax` follows), so no callee-EAX preload is needed.
// ESI is saved and restored by the original (not visible). Verified in the function lab (tests/lab/ZRelayMessage_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZRelayMessage_Command(void* self, void* /*edx*/, uint32_t id, uint32_t a2) {
    if (static_cast<uint16_t>(id) == rd<uint16_t>(self, 0x72)) {
        const void* const target = rdp(self, 0x6E);
        const uint32_t w = rd<uint16_t>(self, 0x74);
        const uint32_t d = rd<uint32_t>(self, 0x76);
        h2::vcall<uint32_t>(target, 71, d, w, a2);
    }
    return 0u;
}

} // namespace h2::impl
