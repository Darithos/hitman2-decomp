// FUN_00418f60 -- 0x00418F60 -- (sysinterfacewintel.cpp) a virtual flag setter: `mov byte ptr [ecx+0x54],1 ; ret`.
// Referenced only as slot 10 of the vtable 0x0063BEC0 (dword 0x0063BEE8): the vtable start is the address the constructors store (`mov dword ptr [esi],0x0063BEC0` at
// 0x004166AF / 0x00416A0D), slot = (0x0063BEE8 - 0x0063BEC0) / 4 = 10. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   void __thiscall FUN_00418f60(void* this);           // plain RET, no stack argument; ECX read first (thiscall)
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_00418f60.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00418f60(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x54, 1);
    return entryEax;
}

} // namespace h2::impl
