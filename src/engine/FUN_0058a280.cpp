// FUN_0058a280 -- 0x0058A280 -- return the ADDRESS of the global 0x00685060 (census r1225 row; a vtable slot only: the dword 0x0065DBC0 inside the tables the
// prep lists, 0x0065D8D0 / 0x0065D918 / 0x0065D968 / 0x0065D9B0 ..., no direct caller).
//
//   void* __thiscall FUN_0058a280(void* this);        // plain RET, no stack argument; ECX is NOT read; EAX = 0x00685060 (`mov eax,0x685060`: an address, no access)
//
// Convention from the bytes: `mov eax,imm32 ; ret` reads neither ECX, EDX nor the stack, so __thiscall-without-arguments and __cdecl() are the same thing.
// Verified in the function lab (tests/lab/FUN_0058a280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_0058a280(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00685060);
}

} // namespace h2::impl
