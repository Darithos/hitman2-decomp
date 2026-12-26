// ZWINGROUP::vf170 -- 0x004B9180 -- lazily cache and return the window this group works with (this->0x5C).
//
//   void* __thiscall ZWINGROUP_vf170(ZWINGROUP* this);                                                // RET
//
// if (!this->0x5C) {
//     if (this.vf115(0x100030)) { this->0x5C = this;  return this; }                                  // only AL of vf115 is tested
//     a = this.vf9();  if (a.vf115(0x10002E)) this->0x5C = this.vf9().vf170();
// }
// return this->0x5C;
// Verified in the function lab (tests/lab/ZWINGROUP_vf170.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINGROUP_vf170(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x5C) != 0) return rdp(self, 0x5C);
    if (h2::vcall<bool>(self, 115, 0x100030u)) {
        wr<uint32_t>(self, 0x5C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
        return self;
    }
    void* const a = h2::vcall<void*>(self, 9);
    if (h2::vcall<bool>(a, 115, 0x10002Eu)) {
        void* const a2 = h2::vcall<void*>(self, 9);
        void* const r = h2::vcall<void*>(a2, 170);
        wr<uint32_t>(self, 0x5C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r)));
    }
    return rdp(self, 0x5C);
}

} // namespace h2::impl
