// ZItem vtable slot 184 -- 0x004738D0 -- tail call of virtual slot 63 with 0x10.
//
//   uint32_t __thiscall ZItem_vf184(ZItem* this);                            // RET; whatever slot 63 returns is returned unchanged
//
// return vcall(this, slot 63, 0x10). Verified in the function lab (tests/lab/ZItem_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf184(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 63, 0x10u);
}

} // namespace h2::impl
