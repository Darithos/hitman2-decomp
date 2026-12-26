// FUN_00551560 -- 0x00551560 -- "Load2" of an optionsmenu.cpp menu class (slot 7 of the vtable 0x0065C608 that the constructor stores at 0x00552256; its scalar deleting destructor is
// FUN_00552550; no direct caller): hand the result of virtual slot 9 of this to 0x005514F0 and return its result.
//
//   uint32_t __thiscall FUN_00551560(void* this);    // plain RET, no stack argument (the vtable caller supplies none); EAX = whatever 0x005514F0 leaves
//
//   a = this->vf009();                               // `mov eax,[esi] ; call [eax+0x24]` (disp 0x24 / 4 = 9, relative to the stored vtable 0x0065C608); its result is the next argument
//   return 0x005514F0(this, a);                      // __thiscall; ends in a computed tail jump `jmp [eax+0xc0]` whose target pops the one stack argument (`push eax ; mov ecx,esi ; call`,
//                                                    // no `add esp` afterwards): arity 1, see FUN_005514f0
//
// Callee-EAX: 0x005514F0 loads `mov eax,[ecx]` (the vtable pointer of the object at this+0x6E) right before its tail jump, so the EAX the slot target starts with never comes from the
// caller's EAX: a plain call is exact. Slot 9 of this class is 0x00422720 (`lea eax,[ecx+0x34] ; ret`); its result is only an argument.
// Verified in the function lab (tests/lab/FUN_00551560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00551560(void* self, void* /*edx*/) {
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x005514F0, self, a);
}

} // namespace h2::impl
