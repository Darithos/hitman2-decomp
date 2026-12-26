// ZSpin_Command -- 0x004ADDB0 -- ZSpin::Command(ushort id, void*) (stdrouts.cpp; vtable 0x0064E1F0 slot 13): handle the spin routine's start / stop commands.
//
//   uint32_t __thiscall ZSpin_Command(void* this, uint32_t id, uint32_t unused);      // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   if ((uint16)id == word[this+0x72]) {                                                // start
//       if (byte[this+0x83] == 0 && byte[this+0x84] == 0) {
//           if (this+0x85 != g_pSysInterface+0x38) dword[this+0x85] = dword[g_pSysInterface+0x38];     // `cmp ecx,eax ; jz`: pointer compare of the two addresses, then a dword copy
//           byte[this+0x83] = 1;  byte[this+0x84] = 1;
//       }
//       this->vf22(0x10);                                                               // call [eax+0x58], 1 stack arg (slot 22 = 0x0042C2B0, RET 4)
//   }
//   if ((uint16)id == word[this+0x74]) {                                                // stop
//       byte[this+0x82] = 1;  byte[this+0x83] = 0;  byte[this+0x84] = 0;
//       if (this+0x85 != g_pSysInterface+0x38) dword[this+0x85] = dword[g_pSysInterface+0x38];
//   }
//   return 0;
//
// Receiver: this = ZSpin (vtable 0x0064E1F0; slot 22 pops 1). The vf22 result is ignored. The global is read once per use (the first is `mov eax,[g] ; add eax,0x38`, the second
// `mov ecx,[g] ; lea eax,[ecx+0x38]`). Verified in the function lab (tests/lab/ZSpin_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSpin_Command(void* self, void* /*edx*/, uint32_t id, uint32_t /*unused*/) {
    const uint16_t w = static_cast<uint16_t>(id);
    if (w == h2::rd<uint16_t>(self, 0x72)) {
        if (h2::rd<uint8_t>(self, 0x83) == 0 && h2::rd<uint8_t>(self, 0x84) == 0) {
            const void* const sys = h2::gp(0x006A8C64);
            const uintptr_t src = reinterpret_cast<uintptr_t>(sys) + 0x38;
            const uintptr_t dst = reinterpret_cast<uintptr_t>(self) + 0x85;
            if (dst != src) h2::wr<uint32_t>(self, 0x85, h2::rd<uint32_t>(sys, 0x38));
            h2::wr<uint8_t>(self, 0x83, 1);
            h2::wr<uint8_t>(self, 0x84, 1);
        }
        h2::vcall<uint32_t>(self, 22, 0x10u);
    }
    if (w == h2::rd<uint16_t>(self, 0x74)) {
        h2::wr<uint8_t>(self, 0x82, 1);
        h2::wr<uint8_t>(self, 0x83, 0);
        h2::wr<uint8_t>(self, 0x84, 0);
        const void* const sys = h2::gp(0x006A8C64);
        const uintptr_t src = reinterpret_cast<uintptr_t>(sys) + 0x38;
        const uintptr_t dst = reinterpret_cast<uintptr_t>(self) + 0x85;
        if (dst != src) h2::wr<uint32_t>(self, 0x85, h2::rd<uint32_t>(sys, 0x38));
    }
    return 0u;
}

} // namespace h2::impl
