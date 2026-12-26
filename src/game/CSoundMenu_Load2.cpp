// CSoundMenu_Load2 -- 0x00550C70 -- "Load2" of CSoundMenu (slot 7 of the vtable 0x0065C3C8 that the constructor stores at 0x005520E1; no direct caller): hand the result of virtual slot 9
// of this to 0x00550100 and return its result.
//
//   uint32_t __thiscall CSoundMenu_Load2(void* this);    // plain RET, no stack argument (the vtable caller supplies none); EAX = the result of 0x00550100 (all of EAX)
//
//   a = this->vf009();                                   // `mov eax,[esi] ; call [eax+0x24]` (disp 0x24 / 4 = 9, relative to the stored vtable 0x0065C3C8); its result is the next argument
//   return 0x00550100(this, a);                          // __thiscall, RET 4 (reads ECX first); `push eax ; mov ecx,esi ; call`
//
// Callee-EAX: 0x00550100 writes EAX in full before every `ret 4` (`lea eax,[esi+0xe0]` ... then `mov eax,[0x006A8C64]` / the result of virtual calls made after that), nothing there
// depends on the EAX it was called with: a plain call is exact. Slot 9 of this class is 0x00422720 (`lea eax,[ecx+0x34] ; ret`); its result is only an argument, not EAX.
// Verified in the function lab (tests/lab/CSoundMenu_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CSoundMenu_Load2(void* self, void* /*edx*/) {
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x00550100, self, a);
}

} // namespace h2::impl
