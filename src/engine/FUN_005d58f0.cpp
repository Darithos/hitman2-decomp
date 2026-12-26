// FUN_005d58f0 -- 0x005D58F0 -- vtable method (slots at 0x0066111C and 0x0066119C): initialise four fields of this: [4] = 0, [0x10] = a, [0xC] = 0, [8] = 0.
//
//   uint32_t __thiscall FUN_005d58f0(void* this, uint32_t a);        // RET 4; EAX = 0 (`xor eax,eax`: all of EAX)
//
//   mov edx,[esp+4] ; xor eax,eax ; mov [ecx+4],eax ; mov [ecx+0x10],edx ; mov [ecx+0xC],eax ; mov [ecx+8],eax ; ret 4
//
// Verified in the function lab (tests/lab/FUN_005d58f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d58f0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 0x10, a);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    return 0u;
}

} // namespace h2::impl
