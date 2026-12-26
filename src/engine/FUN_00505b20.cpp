// FUN_00505b20 -- 0x00505B20 -- (hm2weapons.cpp) slot 0 of the vtable 0x006576F8: returns the global dword 0x0068DD00 (`mov eax,[0x0068DD00] ; ret`).
// The vtable start 0x006576F8 is the address stored by 0x00505B10 (`mov dword ptr [0x006AFB0C],0x006576F8`: a static object's vtable set in an initializer), so this is
// slot (0x006576F8 - 0x006576F8) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00505b20(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x0068DD00];                                 // EAX = the whole dword (pristine value 0x0068DC58, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x0068DD00 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_00505b20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00505b20(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068DD00);
}

} // namespace h2::impl
