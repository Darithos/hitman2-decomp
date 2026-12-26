// CSplashScreen_OnKeyDown -- 0x0054E810 -- CSplashScreen::OnKeyDown(uint key): store the float -1.0f (0xBF800000) at this+0x150 and return false in AL. (Source file mainmenu.cpp.)
//
//   uint32_t __thiscall CSplashScreen_OnKeyDown(void* this, uint32_t key);   // RET 4; the argument is not read; EAX: see below
//
//   [this+0x150] = 0xBF800000;           // `mov dword ptr [ecx+0x150], 0xbf800000` (an integer store of the bit pattern, no x87)
//   return AL = 0;                       // `xor al,al ; ret 4`: ONLY AL is written, so EAX = (caller's EAX & 0xFFFFFF00): `entryEax` (the hook stub passes the caller's EAX in EDX)
//
// The PS2 twin (CSplashScreen::OnKeyDown, field +0x158) returns a full 0 and has the field at another offset: the PC asm wins (field 0x150, partial EAX).
// Referenced only from a vtable slot (data 0x0065C140): no direct caller, the convention comes from the asm (ECX = this, `ret 4`).
// Verified in the function lab (tests/lab/CSplashScreen_OnKeyDown.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CSplashScreen_OnKeyDown(void* self, uint32_t entryEax, uint32_t /*key*/) {
    h2::wr<uint32_t>(self, 0x150, 0xBF800000u);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
