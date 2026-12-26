// ZHitmanActionPoison_CallBack -- 0x005225D0 -- vtable slot 3 of ZHitmanActionPoison (vtable 0x00659218; only reference: the data word 0x00659224): the per-frame callback of the poison action.
//
//   uint32_t __thiscall ZHitmanActionPoison_CallBack(void* this);   // plain RET, no stack argument; EAX: see below (bits 8..31 come from a virtual callee, AL is 1 or 0)
//
//   if ([this+0x14] == 0) {
//       r = this->vf9();                                    // call [vt+0x24], no stack argument (slot target 0x005224D0: plain RET)
//       ++[this+0x14];                                      // re-read AFTER the call
//       return (r & 0xFFFFFF00) | 1;                        // `mov al,1`
//   }
//   this->vf10();                                           // call [vt+0x28] (HidePoison for this class), no stack argument; result dead
//   hitman = [this+8];
//   r = hitman->vf115(0x002003E8);                          // call [vt+0x1CC], one stack argument (ZHITMAN2 slot target 0x0043E880: RET 4), ECX = hitman
//   if ((uint8_t)r != 0) { hitman2 = [this+8]; byte [hitman2+0x115F] = 0; }     // [this+8] re-read
//   return r & 0xFFFFFF00;                                  // `xor al,al`
//
// Callee-EAX: the final EAX keeps bits 8..31 of the LAST virtual result and only AL is written, so vf9 and vf115 go through naked thunks that enter the callee with the original's EAX at the
// call: `mov eax,[ecx]` = the vtable pointer (vf9 receiver = this, any subclass may override it; vf115's receiver is the pointer at this+8).
// Verified in the function lab (tests/lab/ZHitmanActionPoison_CallBack.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x24]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall CallBack_Call9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
// mov eax,[ecx] ; push a1 ; call [eax+0x1CC]
__declspec(naked) uint32_t __stdcall CallBack_Call115(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 1CCh]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionPoison_CallBack(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x14) == 0u) {
        const uint32_t r = CallBack_Call9(self);
        h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) + 1u);
        return (r & 0xFFFFFF00u) | 1u;
    }
    h2::vcall<uint32_t>(self, 10);
    const uint32_t r = CallBack_Call115(h2::rdp(self, 0x08), 0x002003E8u);
    if ((r & 0xFFu) != 0u) h2::wr<uint8_t>(h2::rdp(self, 0x08), 0x115F, 0u);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
