// FUN_00596f30 -- 0x00596F30 -- (vehicle.cpp) a virtual getter: returns the dword at the UNALIGNED offset this+0x4F (`mov eax,[ecx+0x4F] ; ret`; packed class).
// Referenced only as slot 7 of the vtable 0x0065E674 (dword 0x0065E690): the vtable start is the address the constructor 0x00596E90 stores (`mov dword ptr [eax],0x0065E674`
// at 0x00596E99), slot = (0x0065E690 - 0x0065E674) / 4 = 7. Slots 3..6 of the same vtable are the float getters 0x00596EF0 / F00 / F10 / F20. No direct call / jump to it in .text.
//
//   uint32_t __thiscall FUN_00596f30(void* this);       // plain RET, no stack argument; ECX read first (thiscall)
//
// EAX = the dword at this+0x4F (the whole dword, loaded with MOV: no x87). Verified in the function lab (tests/lab/FUN_00596f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596f30(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x4F);
}

} // namespace h2::impl
