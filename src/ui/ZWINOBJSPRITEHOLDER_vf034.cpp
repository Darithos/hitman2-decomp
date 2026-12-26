// ZWINOBJSPRITEHOLDER::vf034 -- 0x005AEFC0 -- destroy the object at this->0x24 (vf0(1)) and clear that field and the two next to it.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf034(ZWINOBJSPRITEHOLDER* this);                          // RET; RETURNS (EAX): see below
//
// o = this->0x24;  r = o ? o.vf0(1) : <caller's EAX>;  this->0x24 = 0;  this->0x1C = 0;  this->0x20 = 0;  return r;
// EAX AUDIT (ENTRY-EAX): with a null object the original never writes EAX (only ECX is loaded), so the CALLER's EAX comes back unchanged (the second parameter is
// `entryEax`, the hook stub passes the caller's EAX in it); otherwise the vf0 result passes straight through (the stores that follow do not use EAX).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf034.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf034(void* self, uint32_t entryEax) {
    void* const obj = rdp(self, 0x24);
    uint32_t r = entryEax;
    if (obj != nullptr) r = h2::vcall<uint32_t>(obj, 0, 1u);
    wr<uint32_t>(self, 0x24, 0);
    wr<uint32_t>(self, 0x1C, 0);
    wr<uint32_t>(self, 0x20, 0);
    return r;
}

} // namespace h2::impl
