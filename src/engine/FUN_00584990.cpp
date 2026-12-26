// FUN_00584990 -- 0x00584990 -- return the ADDRESS of the global 0x00695F50 (census r1225 row; a vtable slot only: the dword 0x0065DA30 inside the tables the
// prep lists, 0x0065D8D0 / 0x0065D918 / 0x0065D968 / 0x0065D9B0 ..., no direct caller).
//
//   void* __thiscall FUN_00584990(void* this);        // plain RET, no stack argument; ECX is NOT read; EAX = 0x00695F50 (`mov eax,0x695f50`: an address, no access)
//
// Convention from the bytes: `mov eax,imm32 ; ret` reads neither ECX, EDX nor the stack, so __thiscall-without-arguments and __cdecl() are the same thing.
// Verified in the function lab (tests/lab/FUN_00584990.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00584990(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00695F50);
}

} // namespace h2::impl
