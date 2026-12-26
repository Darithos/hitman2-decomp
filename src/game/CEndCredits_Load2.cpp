// CEndCredits_Load2 -- 0x00551240 -- "Load2" of CEndCredits (slot 7 of the vtable 0x0065C548 that the constructor stores at 0x005521E1; no direct caller): hand the result of virtual slot 9
// of this to 0x00551110 and return its result.
//
//   uint32_t __thiscall CEndCredits_Load2(void* this);    // plain RET, no stack argument (the vtable caller supplies none); EAX = the result of 0x00551110 (all of EAX)
//
//   a = this->vf009();                                    // `mov eax,[esi] ; call [eax+0x24]` (disp 0x24 / 4 = 9, relative to the stored vtable 0x0065C548); its result is the next argument
//   return 0x00551110(this, a);                           // __thiscall, RET 4 (`sub esp,8 ; push esi ; mov esi,ecx`); `push eax ; mov ecx,esi ; call`
//
// Callee-EAX: 0x00551110 starts `mov eax,[esi+0x6e]` and ends with `call 0x004206E0 ; mov [esi+0x9c],ax ; ... ret 4`: EAX is written before anything and never depends on the EAX it was
// called with. A plain call is exact. Slot 9 of this class is 0x00422720 (`lea eax,[ecx+0x34] ; ret`); its result is only an argument, not EAX.
// Verified in the function lab (tests/lab/CEndCredits_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CEndCredits_Load2(void* self, void* /*edx*/) {
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x00551110, self, a);
}

} // namespace h2::impl
