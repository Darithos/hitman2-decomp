// FUN_00586c20 -- 0x00586C20 -- return the ADDRESS of the global 0x00695F34 (census r1225 row; a vtable slot only: the dword 0x0065DAB0 inside the tables the
// prep lists, 0x0065D8D0 / 0x0065D918 / 0x0065D968 / 0x0065D9B0 ..., no direct caller).
//
//   void* __thiscall FUN_00586c20(void* this);        // plain RET, no stack argument; ECX is NOT read; EAX = 0x00695F34 (`mov eax,0x695f34`: an address, no access)
//
// Convention from the bytes: `mov eax,imm32 ; ret` reads neither ECX, EDX nor the stack, so __thiscall-without-arguments and __cdecl() are the same thing.
// Verified in the function lab (tests/lab/FUN_00586c20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00586c20(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00695F34);
}

} // namespace h2::impl
