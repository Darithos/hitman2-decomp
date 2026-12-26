// FUN_00531260 -- 0x00531260 -- (inline:sysmemnew.h by the prep's guess) slot 0 of the vtable 0x00659D08: returns the global dword 0x00690D5C (`mov eax,[0x00690D5C] ; ret`).
// The vtable start 0x00659D08 is the address stored by 0x00531250 (`mov dword ptr [0x006AFEB8],0x00659D08`: a static object's vtable set in an initializer; also compared at
// 0x0053277E `cmp ebp,0x00659D08`), so this is slot (0x00659D08 - 0x00659D08) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00531260(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x00690D5C];                                 // EAX = the whole dword (pristine value 0x00690D08, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x00690D5C (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_00531260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00531260(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00690D5C);
}

} // namespace h2::impl
