// FUN_005314e0 -- 0x005314E0 -- inline sysmemnew.h constructor-like initialiser: stores two of its stack arguments into this+0 / this+4, lets the stream object `src` (the fourth argument)
// write a value into this+8 and then read four values that are converted to object pointers with the engine object of g_pSysInterface and stored in this+0xC .. +0x18.
//
//   uint32_t __thiscall FUN_005314e0(void* this, uint32_t a1 /*unused*/, uint32_t a2, uint32_t a3, void* src);        // RET 0x10; EAX = this in full (`mov eax,esi`)
//
//   [this] = a2;  [this+4] = a3;
//   0x0042C0E0(src /*ECX*/, this+8);                                 // thiscall, one argument (a pointer to be written), RET 4
//   for (i = 0; i < 4; ++i) {
//       0x0042BDE0(src /*ECX*/, &tmp);                               // thiscall, one argument = the address of a local dword (the original's local is the a2 stack slot), RET 4
//       [this + 0xC + 4*i] = 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, tmp);     // thiscall, one stack argument; g_pSysInterface RE-READ every round (as the original)
//   }
//   return this;
//
// The first argument a1 ([esp+4]) is never read. The original keeps `this` in ESI, the loop counter in EBX (4..1) and the store pointer in EDI.
// Rule (h): alignment filler `lea ebx,[ebx]` (6 bytes, 0x0053150A) before the loop head: pad 0x005314E0(6 bytes, skipped). Result of 0x00424330 is stored in full (`mov [edi],eax`): the callee
// writes the full EAX on both paths (see ZItem_vf177), so a plain call is right. Global read: g_pSysInterface 0x006A8C64 (unchecked pointer, four reads).
// Verified in the function lab (tests/lab/FUN_005314e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005314e0(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2, uint32_t a3, void* src) {
    h2::wr<uint32_t>(self, 4, a3);
    h2::wr<uint32_t>(self, 0, a2);
    h2::callThis<uint32_t>(0x0042C0E0, src, static_cast<uint8_t*>(self) + 8);
    for (uint32_t i = 0; i < 4; ++i) {
        uint32_t tmp;
        h2::callThis<uint32_t>(0x0042BDE0, src, &tmp);
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(self, 0xC + 4 * i, h2::callThis<uint32_t>(0x00424330, engine, tmp));
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
