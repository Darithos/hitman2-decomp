// ZSIGTE_PushPopScene -- 0x004A2E80 -- sigtecon.cpp: when the flag argument's LOW BYTE is zero, clear the two dwords at this+0xB5 / +0xB9 and copy the three dwords at g_pSysInterface+0x7E4
// into this+0xC1 / +0xC5 / +0xC9.
//
//   uint32_t __thiscall ZSIGTE_PushPopScene(void* this, uint32_t flag);   // RET 4; only the low byte of `flag` is tested (`mov dl,[esp+4] ; cmp dl,al`, al = 0)
//   EAX: 0 when the low byte is non-zero (`xor eax,eax`), otherwise the third copied dword ([g_pSysInterface+0x7E8], the last `mov eax,[eax+8]`).
//
//   if (flag & 0xFF) return 0;
//   [this+0xB5] = 0; [this+0xB9] = 0;
//   sys = [0x006A8C64];                              // g_pSysInterface, unchecked pointer, read once
//   [this+0xC1] = [sys+0x7E4]; [this+0xC5] = [sys+0x7E8]; [this+0xC9] = eax = [sys+0x7EC]; return eax;
//
// Verified in the function lab (tests/lab/ZSIGTE_PushPopScene.cpp), full EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSIGTE_PushPopScene(void* self, void* /*edx*/, uint32_t flag) {
    if ((flag & 0xFFu) != 0u) return 0u;
    h2::wr<uint32_t>(self, 0xB5, 0u);
    h2::wr<uint32_t>(self, 0xB9, 0u);
    const void* const sys = h2::rdp(reinterpret_cast<const void*>(0x006A8C64), 0);
    h2::wr<uint32_t>(self, 0xC1, h2::rd<uint32_t>(sys, 0x7E4));
    h2::wr<uint32_t>(self, 0xC5, h2::rd<uint32_t>(sys, 0x7E8));
    const uint32_t last = h2::rd<uint32_t>(sys, 0x7EC);
    h2::wr<uint32_t>(self, 0xC9, last);
    return last;
}

} // namespace h2::impl
