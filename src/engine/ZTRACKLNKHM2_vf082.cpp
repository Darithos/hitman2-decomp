// ZTRACKLNKHM2 vtable slot 82 -- 0x00509A50 -- init: run the ZActor base init, resolve the "ZGEOM_Inventory" child once, and set the mode bits (this+0x7A3).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf082(ZTRACKLNKHM2* this);                       // plain RET (no stack args); EAX = the dword at this+0x40F (NOT void), see below
//
// callThis(0x00464630, this);                                                     // ZActor_vf082 (__thiscall, no stack args); result overwritten
// v = this->0x40F;  if (v == 0) { v = this.vf061(0x00689374 /*"ZGEOM_Inventory"*/, 0);  this->0x40F = v; }     // slot 61 = [eax+0xF4], 2 stack args
// this->0x7A3 = (this->0x7A3 & 0xC7) | 0x04;                                      // byte
// return v;                                                                       // EAX at the RET: the loaded or the freshly stored dword
//
// EAX AT THE RET: the value of this+0x40F (loaded by `mov eax,[esi+0x40F]` or the result of the vf061 call that is stored right after). ZTRACKLNKHM2 has no subclasses, and its slot 61 target
// (0x0043DA30) writes EAX on every path, so no preloading is needed. Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00464630, self);
    uint32_t v = rd<uint32_t>(self, 0x40F);
    if (v == 0) {
        v = h2::vcall<uint32_t>(self, 61, 0x00689374u, 0u);
        wr<uint32_t>(self, 0x40F, v);
    }
    wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>((rd<uint8_t>(self, 0x7A3) & 0xC7u) | 0x04u));
    return v;
}

} // namespace h2::impl
