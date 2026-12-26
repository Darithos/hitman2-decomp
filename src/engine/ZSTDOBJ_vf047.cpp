// ZSTDOBJ::vf047 -- 0x004551A0 -- run the helper at 0x0043D270 with the argument, then clear bit 0 of this->0x14 when bits 1..3 are all clear.
//
//   uint32_t __thiscall ZSTDOBJ_vf047(ZSTDOBJ* this, uint32_t a);                                      // RET 4; RETURNS the flag word f (the value stored back when bits 1..3 were clear)
//
// 0x0043D270(this, a)  [original code: only the low byte of a is used to set / clear flag bit 3 of this->0x14];
// f = this->0x14;  if (!(f & 0xE)) { f &= ~1; this->0x14 = f; }  return f;       // EAX = the reloaded this->0x14, with bit 0 cleared on the store path
// Verified in the function lab (tests/lab/ZSTDOBJ_vf047.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_vf047(void* self, void* /*edx*/, uint32_t a) {
    h2::callThis<void>(0x0043D270u, self, a);
    uint32_t f = rd<uint32_t>(self, 0x14);
    if ((f & 0xEu) == 0) {
        f &= 0xFFFFFFFEu;
        wr<uint32_t>(self, 0x14, f);
    }
    return f;
}

} // namespace h2::impl
