// FUN_005ed6f0 -- 0x005ED6F0 -- virtual method returning the constant 3 (`mov eax,3 ; ret`).
//
//   uint32_t __thiscall FUN_005ed6f0(void* this);       // plain RET, no stack argument; ECX is not read; EAX = 3 (`mov eax,imm`: all of EAX)
//
// Referenced only from vtables (data refs 0x0065C848 and 0x00661700, i.e. slot 12 of the class with vtable 0x006616D0); no direct caller. A virtual method that ends in a plain
// RET pops nothing, so it takes no stack argument.
// Verified in the function lab (tests/lab/FUN_005ed6f0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005ed6f0(void* /*self*/, void* /*edx*/) {
    return 3u;
}

} // namespace h2::impl
