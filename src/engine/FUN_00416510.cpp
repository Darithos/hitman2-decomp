// FUN_00416510 -- 0x00416510 -- (cconfiguration.cpp) a constant virtual getter: `mov eax,0x000F4240 ; ret` (1,000,000).
// Referenced only as slot 1 of the vtable 0x0063BEB4 (dword 0x0063BEB8): the vtable is stored by 0x00416205 (`mov dword ptr [eax],0x0063BEB4` into a fresh 0x10-byte
// allocation whose dword +0xC gets the function pointer 0x00416240), slot = (0x0063BEB8 - 0x0063BEB4) / 4 = 1. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00416510(void* this);       // plain RET, no stack argument, ECX not read
//
// EAX = 1000000 (the whole EAX is written). Verified in the function lab (tests/lab/FUN_00416510.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00416510(void* /*ecx*/, void* /*edx*/) {
    return 1000000u;
}

} // namespace h2::impl
