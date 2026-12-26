// FUN_0040d370 -- 0x0040D370 -- send (a3 != 0) or post (a3 == 0) the object's registered window message with a packed wParam.
//
//   uint32_t __thiscall FUN_0040d370(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = the API's result in full, or 0 on the send path without a target
//
//   hwnd = [this+0x24] ; msg = [this+4] ; wparam = ([this+8] << 8) + a1 ;
//   if ((uint8_t)a3 != 0) {                                    // `mov al,[esp+0xc] ; test al,al`: only the low byte of a3 counts
//       if (hwnd == 0) return 0 ;                              // EAX = the loaded hwnd = 0
//       return USER32!SendMessageA(0, msg, wparam, a2) ;       // `call [0x0063B24C]` (IAT, __stdcall, 4 arguments): the first argument is the constant 0 (the original pushes 0, not hwnd)
//   }
//   if (hwnd == 0) hwnd = 0xFFFF ;                             // HWND_BROADCAST
//   return USER32!PostMessageA(hwnd, msg, wparam, a2) ;        // `call [0x0063B248]` (IAT, __stdcall, 4 arguments)
//
// Reads [this+0x24] first, then +8, then +4, like the original. Verified in the function lab (tests/lab/FUN_0040d370.cpp: both IAT slots are patched with logging __stdcall mocks; the real
// APIs never run). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040d370(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    typedef uint32_t(__stdcall * Api4)(uint32_t, uint32_t, uint32_t, uint32_t);
    uint32_t hwnd = h2::rd<uint32_t>(self, 0x24);
    if ((uint8_t)a3 != 0) {
        if (hwnd == 0u) return 0u;
        const uint32_t hi = h2::rd<uint32_t>(self, 8);
        const uint32_t msg = h2::rd<uint32_t>(self, 4);
        return reinterpret_cast<Api4>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B24C)))(0u, msg, (hi << 8) + a1, a2);
    }
    if (hwnd == 0u) hwnd = 0xFFFFu;
    const uint32_t hi = h2::rd<uint32_t>(self, 8);
    const uint32_t msg = h2::rd<uint32_t>(self, 4);
    return reinterpret_cast<Api4>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B248)))(hwnd, msg, (hi << 8) + a1, a2);
}

} // namespace h2::impl
