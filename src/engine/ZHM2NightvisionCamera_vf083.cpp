// ZHM2NightvisionCamera vtable slot 83 -- 0x004EEFD0 -- switch the night-vision overlay on: set a 4-float rectangle (0,0,1,1) through vf136, point the camera at the item stored at +0x19B
// through vf155, and run 0x004EEDB0(1).
//
//   uint32_t __thiscall ZHM2NightvisionCamera_vf083(ZHM2NightvisionCamera* this);   // plain RET; EAX = the result of the 0x004EEDB0 call (the last call)
//
// float rc[4] = { 0.0f, 0.0f, 1.0f, 1.0f };                 -- a 16-byte local (the original's whole frame is `sub esp,0x10`); bit patterns 0, 0, 0x3F800000, 0x3F800000
// this.vf136(rc)                                            -- `call [vtable+0x220]`, 1 stack arg (the address of the local), result ignored
// a = this->0x19B;  this->0x2C = 5;                         (dword at an odd offset; a is read BEFORE the store)
// this.vf155(a)                                             -- `call [vtable+0x26C]`, 1 stack arg, result ignored (the vtable is read again after vf136 returned)
// return 0x004EEDB0(this, 1)                                -- __thiscall, 1 stack arg (RET 4); its EAX stays in EAX at the RET
//
// EAX AT THE RET: 0x004EEDB0 writes EAX before it can return (its 4th instruction is `mov eax,[edi+0x19b]`; every exit leaves a call result or a loaded value in EAX, read in
// decomp/lab/004EEDB0.asm), so it never hands back the EAX it was entered with and a plain call reproduces it.
// Verified in the function lab (tests/lab/ZHM2NightvisionCamera_vf083.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2NightvisionCamera_vf083(void* self, void* /*edx*/) {
    uint32_t rc[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::vcall<uint32_t>(self, 136, static_cast<void*>(rc));
    const uint32_t a = rd<uint32_t>(self, 0x19B);
    wr<uint32_t>(self, 0x2C, 5u);
    h2::vcall<uint32_t>(self, 155, a);
    return h2::callThis<uint32_t>(0x004EEDB0, self, 1u);
}

} // namespace h2::impl
