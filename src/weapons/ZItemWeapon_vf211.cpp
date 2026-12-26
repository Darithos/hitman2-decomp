// ZItemWeapon vtable slot 211 -- 0x00476E60 -- store a bool as 0/1 in the byte at +0xA6.
// 
//   uint8_t __thiscall ZItemWeapon_vf211(ZItemWeapon* this, bool flag);      // RET 4; only the low byte of the argument is tested; RETURNS it in AL
//
// EAX at RET: the original does `mov al,[esp+4]; test al,al` and returns with it, so AL = the UNNORMALISED argument byte (returned here); EAX bits 8..31 are
// whatever the CALLER had in EAX on entry (not reproducible, and nothing can sensibly read them: the 1-argument call sites of slot 211 on this class
// (0045EE13, 0045EE1F, 0045EE2D, 0045EE39, 0045C48C) ignore EAX; the readers the audit counts are other classes' slot-211 methods, which return a bool).
// Verified in the function lab (tests/lab/ZItemWeapon_vf211.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint8_t __fastcall ZItemWeapon_vf211(void* self, void* /*edx*/, uint8_t flag) {
    wr<uint8_t>(self, 0xA6, flag != 0 ? 1 : 0);
    return flag;
}

} // namespace h2::impl
