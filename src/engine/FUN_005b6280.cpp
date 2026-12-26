// FUN_005b6280 -- 0x005B6280 -- (iozip.cpp) a virtual flag setter: `mov byte ptr [ecx+0x21],1 ; ret`.
// Referenced only as slot 24 of the vtable 0x0065F418 (dword 0x0065F478): the vtable start is the address the constructors store (`mov dword ptr [esi],0x0065F418` at
// 0x005B6172 / 0x005B62EE), slot = (0x0065F478 - 0x0065F418) / 4 = 24. Slot 23 (0x005B6270) is the matching clearer. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   void __thiscall FUN_005b6280(void* this);           // plain RET, no stack argument; ECX read first (thiscall)
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005b6280.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6280(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x21, 1);
    return entryEax;
}

} // namespace h2::impl
