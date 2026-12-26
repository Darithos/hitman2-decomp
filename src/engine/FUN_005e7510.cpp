// FUN_005e7510 -- 0x005E7510 -- (scriptvm.cpp) a virtual getter: returns the dword at this+0x70 (`mov eax,[ecx+0x70] ; ret`).
// Referenced only as slot 8 of the vtable 0x006613B4 (dword 0x006613D4): the vtable start is the address the constructors store (`mov dword ptr [esi],0x006613B4` at
// 0x005E7020 / 0x005E72BD), slot = (0x006613D4 - 0x006613B4) / 4 = 8. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_005e7510(void* this);       // plain RET, no stack argument; ECX read first (thiscall)
//
// EAX = this->0x70 (the whole dword). Verified in the function lab (tests/lab/FUN_005e7510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7510(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x70);
}

} // namespace h2::impl
