// CCutSequenceSoundInRoot_LoadInit -- 0x004947F0 -- load-time init of the "sound in root" cut-sequence event: run the base loader 0x00493F50 on the script record `a`, read a flag from it
// (0x005C1330 -> byte this+0x7A = value != 0), look up a message id through the engine object (0x004206E0) and store its low word at this+0x7B, clear this+0x72.
//
//   uint32_t __thiscall CCutSequenceSoundInRoot_LoadInit(void* this, void* a);       // RET 4; EAX = the full result of 0x004206E0
//
//   0x00493F50(this, a);                                   // __thiscall, RET 4 (stores 0x005C1330(a) at this+0x72); result ignored
//   v = 0x005C1330(a);                                     // __thiscall (ECX = a), plain RET; writes all of EAX
//   [this+0x7A] (byte) = (v != 0);                         // test eax,eax ; setnz al ; mov [esi+0x7a],al
//   r = 0x004206E0(sys->0x98, 0x00686A4C, 0, 0x006886C0, 0x9D6);   // __thiscall, RET 0x10 (4 stack args)
//   [this+0x7B] (word) = (uint16_t)r;  [this+0x72] = 0;  return r;
//
// Callee-EAX: 0x004206E0 builds an SEH frame in its prologue (`mov eax,fs:[0]`), so it never leaves the caller's EAX; the AX result (`mov ax,bx`) keeps the upper half of the callee's own
// EAX, which a plain call returns as is. Global 0x006A8C64 read once. The two strings are .data addresses.
// Verified in the function lab (tests/lab/CCutSequenceSoundInRoot_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundInRoot_LoadInit(void* self, void* /*edx*/, void* a) {
    h2::callThis<uint32_t>(0x00493F50, self, a);
    const uint32_t v = h2::callThis<uint32_t>(0x005C1330, a);
    h2::wr<uint8_t>(self, 0x7A, v != 0u ? 1 : 0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, helper, reinterpret_cast<uint32_t>(h2::gaddr(0x00686A4C)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x006886C0)), 0x9D6u);
    h2::wr<uint16_t>(self, 0x7B, static_cast<uint16_t>(r));
    h2::wr<uint32_t>(self, 0x72, 0u);
    return r;
}

} // namespace h2::impl
