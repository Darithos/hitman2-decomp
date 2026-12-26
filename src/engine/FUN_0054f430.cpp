// FUN_0054f430 -- 0x0054F430 -- "Load2" of an optionsmenu.cpp menu class (slot 7 of the vtable 0x0065C308 that the constructor stores at 0x00552066; its scalar deleting
// destructor is FUN_00552490; no direct caller): hand the result of virtual slot 9 of this to 0x0054F3A0 and return its result.
//
//   uint32_t __thiscall FUN_0054f430(void* this);    // plain RET, no stack argument (the vtable caller supplies none); EAX = the result of 0x0054F3A0 (all of EAX)
//
//   a = this->vf009();                               // `mov eax,[esi] ; call [eax+0x24]` (disp 0x24 / 4 = 9, relative to the stored vtable 0x0065C308); its result is the next argument
//   return 0x0054F3A0(this, a);                      // __thiscall, RET 4 (reads ECX first); `push eax ; mov ecx,esi ; call`
//
// Callee-EAX: 0x0054F3A0 ends `call 0x0054C7C0 ; pop edi ; pop esi ; ret 4` and 0x0054C7C0 starts `mov eax,[esp+4]` and never writes EAX again, so EAX at 0x0054F3A0's ret never
// depends on the EAX it was called with: a plain call is exact. Slot 9 of this class is 0x00422720 (`lea eax,[ecx+0x34] ; ret`, the same in the vtables of all eight classes of this
// file); its result is only an argument, not EAX.
// Verified in the function lab (tests/lab/FUN_0054f430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054f430(void* self, void* /*edx*/) {
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x0054F3A0, self, a);
}

} // namespace h2::impl
