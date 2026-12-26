// FUN_00462ff0 -- 0x00462FF0 -- getter: return the dword at this+0x1AF (an unaligned field).
//
//   uint32_t __thiscall FUN_00462ff0(void* this);     // plain RET, no stack argument; EAX = [this+0x1AF] (all of EAX)
//
//   return [this+0x1AF] ;                              // `mov eax,[ecx+0x1AF] ; ret`
//
// One direct caller (0x00567165: `mov ecx,[edi+0x14] ; call 0x00462FF0 ; mov edi,eax`, nothing pushed, EAX read): __thiscall, no stack argument.
// Verified in the function lab (tests/lab/FUN_00462ff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00462ff0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x1AF);
}

} // namespace h2::impl
