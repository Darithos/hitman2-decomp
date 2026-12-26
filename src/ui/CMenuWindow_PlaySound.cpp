// CMenuWindow_PlaySound -- 0x0054C760 -- mainmenu.cpp: throttled menu sound. When the sound object g_pSysInterface[0x189C] exists and the window's flag byte this[0x96] is set, and at least 11 time
// units have passed since the last time (g_pSysInterface[0x28] - this[0x82] > 10, signed), remember the new time in this[0x82] and tail-call 0x00441300(engine[0xAD8], a1).
//
//   uint32_t __thiscall CMenuWindow_PlaySound(void* this, uint32_t a1);   // RET 4; EAX = 0 when [sys+0x189C] == 0;  [sys+0x189C] & 0xFFFFFF00 when this[0x96] == 0 (`mov al,[ecx+0x96]` = 0);
//                                                                         //   sys+0x28 (the `lea eax,[edx+0x28]`) when the time test fails;  else the tail callee's EAX
//
//   sys = [0x006A8C64]; p = [sys+0x189C]; if (!p) return 0;  if (!this[0x96]) return p & ~0xFF;
//   d = [sys+0x28] - this[0x82] (dword, unaligned);  if (d <= 10 /* signed `jle` */) return &sys[0x28];
//   if (&this[0x82] != &sys[0x28]) { this[0x82] = sys[0x28]; sys = [0x006A8C64] (re-read); }       // the alias branch is unreachable when the compare above passed (d would be 0), kept for fidelity
//   return 0x00441300(this = sys[0x98][0xAD8], a1);     // `jmp 0x00441300` (tail jump: RET 4, a1 stays the callee's stack argument; the callee writes EAX before anything else)
//
// 0x00441300 (28 bytes) ignores ECX itself but the original loads ECX = engine[0xAD8] before the jump; it is passed through. The `push esi / push edi` ... `pop edi / pop esi` pair in the middle
// is balanced before the jump. Verified in the function lab (tests/lab/CMenuWindow_PlaySound.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CMenuWindow_PlaySound(void* self, void* /*edx*/, uint32_t a1) {
    void* sys = h2::gp(0x006A8C64u);
    const uint32_t p = h2::rd<uint32_t>(sys, 0x189Cu);
    if (p == 0u) return p;
    if (h2::rd<uint8_t>(self, 0x96u) == 0u) return p & 0xFFFFFF00u;
    const uint32_t now = h2::rd<uint32_t>(sys, 0x28u);
    const uint32_t last = h2::rd<uint32_t>(self, 0x82u);
    void* const q = static_cast<uint8_t*>(sys) + 0x28;
    void* const slot = static_cast<uint8_t*>(self) + 0x82;
    if (static_cast<int32_t>(now - last) <= 10) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(q));
    if (slot != q) {
        h2::wr<uint32_t>(slot, 0u, h2::rd<uint32_t>(q, 0u));
        sys = h2::gp(0x006A8C64u);
    }
    void* const engine = h2::rdp(sys, 0x98u);
    void* const target = h2::rdp(engine, 0xAD8u);
    return h2::callThis<uint32_t>(0x00441300u, target, a1);
}

} // namespace h2::impl
