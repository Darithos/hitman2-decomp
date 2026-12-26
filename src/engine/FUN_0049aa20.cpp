// FUN_0049aa20 -- 0x0049AA20 -- (eventsbase.cpp) slot 0 of the vtable 0x0064CA34: returns the global dword 0x00688EA8 (`mov eax,[0x00688EA8] ; ret`).
// The vtable start 0x0064CA34 is the address stored by 0x0049AA10 (`mov dword ptr [0x006AC844],0x0064CA34 ; ret`: a static object's vtable set in an initializer), so this is
// slot (0x0064CA34 - 0x0064CA34) / 4 = 0. Only reference: that vtable dword; no direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_0049aa20(void* this);       // plain RET, no stack argument, ECX not read (a virtual method of a static object; thiscall by its vtable slot)
//
//   return [0x00688EA8];                                 // EAX = the whole dword (pristine value 0x00688D58, a pointer into .data; only returned, never dereferenced)
//
// Global read: 0x00688EA8 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_0049aa20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049aa20(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00688EA8);
}

} // namespace h2::impl
