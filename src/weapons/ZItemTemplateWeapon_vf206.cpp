// ZItemTemplateWeapon vtable slot 206 -- 0x004756E0 -- pick the first fire-mode/ammo kind in a fixed fallback cycle whose bit is set in the mask returned by vf197.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf206(ZItemTemplateWeapon* this, uint32_t kind);   // RET 4; EAX = kind (mask empty) or the chosen kind (all 32 bits written)
//
//   mask = this->vf197();                       // slot 197 (+0x314): ZItemTemplateWeapon_vf197 = `mov eax,[ecx+0xB4]; ret` (the Operation field), RET 0
//   if (mask == 0) return kind;                 // `mov eax,[esp+8]`: the argument, untouched
//   for (;;) {                                  // fallback cycle through the jump table at 0x0047573C (4 entries, values > 3 skip the table and stay as they are):
//       if (kind <= 3) kind = { 1, 3, 0, 2 }[kind];     //   0 -> 1, 1 -> 3, 2 -> 0, 3 -> 2          (unsigned compare: `cmp esi,3 ; ja`)
//       mask = this->vf197();                    //   re-called on EVERY iteration (the original re-reads it; a mock/real value may change)
//       if ((mask >> (kind & 31)) & 1) return kind;     // `mov ecx,esi; shr eax,cl; test al,1` -- the CPU masks the shift count to 5 bits
//   }
// The loop is as endless as the original: with a mask that never has the bit of any kind in the cycle it never ends (the real mask always has one of bits 0..3).
//
// EAX at each ret is written in full (`mov eax,[esp+8]` / `mov eax,esi`); slot 197 of ZItemTemplateWeapon/ZHM2ItemTemplateWeapon (0x00475760) writes EAX in full (checked: leaky=False),
// and its result is only tested, so the vcall result needs no EAX preload. The receiver is `this` (own class family), not a loaded pointer.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf206.cpp): every jump-table target and the > 3 path executed. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf206(void* self, void* /*edx*/, uint32_t kind) {
    if (h2::vcall<uint32_t>(self, 197) == 0u) return kind;
    for (;;) {
        switch (kind) {
            case 0: kind = 1; break;
            case 1: kind = 3; break;
            case 2: kind = 0; break;
            case 3: kind = 2; break;
            default: break;
        }
        const uint32_t mask = h2::vcall<uint32_t>(self, 197);
        if (((mask >> (kind & 31u)) & 1u) != 0u) return kind;
    }
}

} // namespace h2::impl
