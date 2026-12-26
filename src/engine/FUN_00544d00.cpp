// FUN_00544d00 -- 0x00544D00 -- (ingamemenu.cpp) slot 0 of the vtable 0x0065B56C: returns the global dword 0x00691D70 (`mov eax,[0x00691D70] ; ret`).
// The vtable start 0x0065B56C is the address stored by 0x00544CF0 (`mov dword ptr [0x006B0278],0x0065B56C`: a static object's vtable set in an initializer), so this is
// slot (0x0065B56C - 0x0065B56C) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_00544d00(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x00691D70];                                 // EAX = the whole dword (pristine value 0x00691D38, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x00691D70 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_00544d00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00544d00(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00691D70);
}

} // namespace h2::impl
