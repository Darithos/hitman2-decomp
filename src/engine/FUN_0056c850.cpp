// FUN_0056c850 -- 0x0056C850 -- return the ADDRESS of the global 0x00693AC8 (census r1225 row; a vtable slot only: the dword 0x0065D758 inside the tables the
// prep lists, 0x0065D570 / 0x0065D5B8 / 0x0065D600 / 0x0065D648 ..., no direct caller).
//
//   void* __thiscall FUN_0056c850(void* this);        // plain RET, no stack argument; ECX is NOT read; EAX = 0x00693AC8 (`mov eax,0x693ac8`: an address, no access)
//
// Convention from the bytes: `mov eax,imm32 ; ret` reads neither ECX, EDX nor the stack, so __thiscall-without-arguments and __cdecl() are the same thing.
// Verified in the function lab (tests/lab/FUN_0056c850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_0056c850(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00693AC8);
}

} // namespace h2::impl
