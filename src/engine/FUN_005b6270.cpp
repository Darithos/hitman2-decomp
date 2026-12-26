// FUN_005b6270 -- 0x005B6270 -- (iozip.cpp) a virtual flag clearer: `mov byte ptr [ecx+0x21],0 ; ret`.
// Referenced only as slot 23 of the vtable 0x0065F418 (dword 0x0065F474): the vtable start is the address the constructors store (`mov dword ptr [esi],0x0065F418` at
// 0x005B6172 / 0x005B62EE), slot = (0x0065F474 - 0x0065F418) / 4 = 23. Slot 24 (0x005B6280) is the matching setter. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   void __thiscall FUN_005b6270(void* this);           // plain RET, no stack argument; ECX read first (thiscall)
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005b6270.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6270(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x21, 0);
    return entryEax;
}

} // namespace h2::impl
