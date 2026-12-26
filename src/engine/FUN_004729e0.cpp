// FUN_004729e0 -- 0x004729E0 -- (ziklnkobjactions.cpp) slot 0 of the vtable 0x006489F4: returns the global dword 0x00686C00 (`mov eax,[0x00686C00] ; ret`).
// The vtable start 0x006489F4 is the address stored by 0x004729D0 (`mov dword ptr [0x006AB9B8],0x006489F4`: a static object's vtable set in an initializer), so this is
// slot (0x006489F4 - 0x006489F4) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_004729e0(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x00686C00];                                 // EAX = the whole dword (pristine value 0x00686B58, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x00686C00 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_004729e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004729e0(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00686C00);
}

} // namespace h2::impl
