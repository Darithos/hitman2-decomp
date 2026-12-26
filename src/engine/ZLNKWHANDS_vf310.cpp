// ZLNKWHANDS::vf310 -- 0x004810B0 -- the object the embedded sub-object at this+0x30C reports (vf4), if it also answers vf115(0x1007D2) with a non-zero AL; else null.
//
//   void* __thiscall ZLNKWHANDS_vf310(ZLNKWHANDS* this);                                                        // RET
//
// p = (this + 0x30C).vf4();  if (!p) return null;  return p.vf115(0x1007D2) ? p : null;            // only AL of vf115 is tested
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf310.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLNKWHANDS_vf310(void* self, void* /*edx*/) {
    uint8_t* const sub = static_cast<uint8_t*>(self) + 0x30C;
    void* const p = h2::vcall<void*>(sub, 4);
    if (p == nullptr) return nullptr;
    return h2::vcall<bool>(p, 115, 0x1007D2u) ? p : nullptr;
}

} // namespace h2::impl
