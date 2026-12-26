// FUN_00563da0 -- 0x00563DA0 -- return the ADDRESS of the global 0x006939B4 (census r1225 row; a vtable slot only: the dword 0x0065D5A8 inside the table the
// prep lists, 0x0065D570, no direct caller).
//
//   void* __thiscall FUN_00563da0(void* this);        // plain RET, no stack argument; ECX is NOT read; EAX = 0x006939B4 (`mov eax,0x6939b4`: an address, no access)
//
// Convention from the bytes: `mov eax,imm32 ; ret` reads neither ECX, EDX nor the stack, so __thiscall-without-arguments and __cdecl() are the same thing.
// Verified in the function lab (tests/lab/FUN_00563da0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00563da0(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x006939B4);
}

} // namespace h2::impl
