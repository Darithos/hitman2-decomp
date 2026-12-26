// CInvDetails_EnableMouse -- 0x005473A0 -- (invdetails.cpp) set the mouse-enabled flag at this->0x5A; the first time (flag was 0) also copy two dwords of the system interface
// (g_pSysInterface +0x7E4 / +0x7E8, the mouse position) into this->0x0C / this->0x10. Callers: Command 0x00548C43 / 0x00548C59 / 0x00548CE3, FrameUpdate 0x0054916F (`push x ; mov ecx,esi ; call`).
//
//   uint32_t __thiscall CInvDetails_EnableMouse(void* this, uint32_t a1);   // RET 4; only the low byte of a1 is read (`mov al,[esp+4]` / `mov dl,[esp+4]`)
//
//   cur = this->0x5A (byte);
//   if (cur == 0) {
//       this->0x0C = g_pSysInterface->0x7E4;                    // g_pSysInterface (0x006A8C64) is read TWICE, once per dword (`mov eax,[g]` before each load)
//       this->0x10 = g_pSysInterface->0x7E8;
//       this->0x5A = (uint8_t)a1;
//       return ((uint32_t)g_pSysInterface & 0xFFFFFF00) | (uint8_t)a1;    // EAX = the pointer loaded by the SECOND `mov eax,[g]` with `mov al,[esp+4]` over its low byte
//   }
//   this->0x5A = (uint8_t)a1;
//   return (entryEax & 0xFFFFFF00) | cur;                       // `mov al,[ecx+0x5a]` writes only AL: EAX bits 8..31 are the CALLER's EAX (entryEax)
//
// The hook stub copies the caller's EAX into EDX for the parameter named entryEax.
// Verified in the function lab (tests/lab/CInvDetails_EnableMouse.cpp), original entered through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CInvDetails_EnableMouse(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t cur = h2::rd<uint8_t>(self, 0x5A);
    if (cur == 0) {
        const void* const sys1 = h2::gp(0x006A8C64);
        h2::wr<uint32_t>(self, 0x0C, h2::rd<uint32_t>(sys1, 0x7E4));
        const void* const sys2 = h2::gp(0x006A8C64);
        const uint32_t e2 = h2::rd<uint32_t>(sys2, 0x7E8);
        h2::wr<uint32_t>(self, 0x10, e2);
        h2::wr<uint8_t>(self, 0x5A, static_cast<uint8_t>(a1));
        return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys2)) & 0xFFFFFF00u) | (a1 & 0xFFu);
    }
    h2::wr<uint8_t>(self, 0x5A, static_cast<uint8_t>(a1));
    return (entryEax & 0xFFFFFF00u) | cur;
}

} // namespace h2::impl
