// FUN_0054d4a0 -- 0x0054D4A0 -- (mainmenu.cpp) slot 0 of the vtable 0x0065BD9C: returns the global dword 0x00692828 (`mov eax,[0x00692828] ; ret`).
// The vtable start 0x0065BD9C is the address stored by 0x0054D490 (`mov dword ptr [0x006B05BC],0x0065BD9C ; ret`: a static object's vtable set in an initializer), so this is
// slot (0x0065BD9C - 0x0065BD9C) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_0054d4a0(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x00692828];                                 // EAX = the whole dword (pristine value 0x006927B8, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x00692828 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_0054d4a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054d4a0(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00692828);
}

} // namespace h2::impl
