// CCreditsMenu_Load2 -- 0x00550D70 -- "Load2" of CCreditsMenu (slot 7 of the vtable 0x0065C488 that the constructor stores at 0x00552161; no direct caller): hand the result of virtual
// slot 9 of this to 0x00550C90 and return its result.
//
//   uint32_t __thiscall CCreditsMenu_Load2(void* this);    // plain RET, no stack argument (the vtable caller supplies none); EAX = the result of 0x00550C90
//
//   a = this->vf009();                                     // `mov eax,[esi] ; call [eax+0x24]` (disp 0x24 / 4 = 9, relative to the stored vtable 0x0065C488); its result is the next argument
//   return 0x00550C90(this, a);                            // __thiscall, RET 4 (`sub esp,8 ; push esi ; mov esi,ecx`); `push eax ; mov ecx,esi ; call`
//
// Callee-EAX: 0x00550C90 starts `mov ecx,[esp+0x10] ; call 0x005C1430`, and 0x005C1430 writes all of EAX (`mov eax,edx`) on every path, so the EAX this call is entered with never
// reaches the ret of 0x00550C90 (later EAX values are results of its own virtual calls and `fnstsw ax`). A plain call is exact.
// Slot 9 of this class is 0x00422720 (`lea eax,[ecx+0x34] ; ret`); its result is only an argument, not EAX.
// Verified in the function lab (tests/lab/CCreditsMenu_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCreditsMenu_Load2(void* self, void* /*edx*/) {
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x00550C90, self, a);
}

} // namespace h2::impl
