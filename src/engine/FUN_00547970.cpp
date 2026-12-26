// FUN_00547970 -- 0x00547970 -- (invdetails.cpp) slot 0 of the vtable 0x0065B7E8: returns the global dword 0x006921B0 (`mov eax,[0x006921B0] ; ret`).
// The vtable start 0x0065B7E8 is the address stored by 0x00547960 (`mov dword ptr [0x006B03A8],0x0065B7E8`: a static object's vtable set in an initializer), so this is
// slot (0x0065B7E8 - 0x0065B7E8) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00547970(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x006921B0];                                 // EAX = the whole dword (pristine value 0x00691FF0, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x006921B0 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_00547970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00547970(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006921B0);
}

} // namespace h2::impl
