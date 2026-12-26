// ZBloodSplatters constructor -- 0x0044D6F0 -- base constructor, vtable, then the object's embedded entry arrays are zeroed and the array pointers/limits are set.
//
//   ZBloodSplatters* __thiscall ZBloodSplatters_ctor(ZBloodSplatters* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (`mov eax,esi`)
//
//   callThis(0x0044BFB0, this, a1, a2, a3);              // base constructor (RET 12, result ignored: the original reloads EAX/ECX afterwards)
//   [0x00] = 0x00645448;                                 // vtable (overwrites the base class's 0x00645018)
//   for (i = 0; i < 0x20; ++i) dword[this+0x158 + 4*i] = 0;        // `xor eax,eax; mov ecx,0x20; rep stosd` (forward, DF clear): 0x158..0x1D7
//   dword[this+0x378 .. +0x384] = 0   (4 dwords)
//   [0x40] = this+0x158;  [0x44] = this+0x1D8;  [0x48] = this+0x1F8;  [0x4C] = this+0x278;  [0x50] = this+0x2F8;  [0x54] = this+0x378;
//   [0x1C] = 0x20;  [0x20] = 4;  [0x18] = 0x10;
//   return this;
// EAX AT THE RET: the object pointer, a full write (`mov eax,esi`) on the single path; no callee result reaches EAX.
// The `rep stosd` is written as a plain forward store loop through a volatile pointer (same bytes, same order; the 0x20 dwords do not overlap anything else the function touches).
// NOT CHECKED BY THE LAB (assumptions): the base constructor 0x0044BFB0 is mocked (it calls 0x00455100 and writes this+0x18..0x3C and the vtable); the original keeps `this` in ESI
// across it and its only stack-argument use is the three pass-through arguments. Direction flag assumed clear (MSVC ABI).
// Verified in the function lab (tests/lab/ZBloodSplatters_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0044BFB0, self, a1, a2, a3);
    uint8_t* const o = static_cast<uint8_t*>(self);
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::wr<uint32_t>(self, 0x00, 0x00645448u);
    volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(o + 0x158);
    for (uint32_t n = 0x20; n != 0; --n) *d++ = 0;
    volatile uint32_t* z = reinterpret_cast<volatile uint32_t*>(o + 0x378);
    z[0] = 0; z[1] = 0; z[2] = 0; z[3] = 0;
    h2::wr<uint32_t>(self, 0x40, me + 0x158);
    h2::wr<uint32_t>(self, 0x44, me + 0x1D8);
    h2::wr<uint32_t>(self, 0x48, me + 0x1F8);
    h2::wr<uint32_t>(self, 0x4C, me + 0x278);
    h2::wr<uint32_t>(self, 0x50, me + 0x2F8);
    h2::wr<uint32_t>(self, 0x54, me + 0x378);
    h2::wr<uint32_t>(self, 0x1C, 0x20u);
    h2::wr<uint32_t>(self, 0x20, 4u);
    h2::wr<uint32_t>(self, 0x18, 0x10u);
    return me;
}

} // namespace h2::impl
