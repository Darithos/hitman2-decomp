// FUN_00598890 -- 0x00598890 -- CMoveAlongPath setter: this[0x24] = a1, this[0x28] = a2 (two pointers into the path points).
//
//   uint32_t __thiscall FUN_00598890(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = a1 (the first argument; EDX = a2 is not returned)
//
//   mov eax,[esp+4] ; mov edx,[esp+8] ; mov [ecx+0x24],eax ; mov [ecx+0x28],edx ; ret 8
//
// Verified in the function lab (tests/lab/FUN_00598890.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598890(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 0x24, a1);
    h2::wr<uint32_t>(self, 0x28, a2);
    return a1;
}

} // namespace h2::impl
