// ZItem vtable slot 183 -- 0x004864F0 -- tail call of virtual slot 62 with (0x10, 0).
//
//   uint32_t __thiscall ZItem_vf183(ZItem* this);                            // RET; whatever slot 62 returns is returned unchanged
//
// return vcall(this, slot 62, 0x10, 0). Verified in the function lab (tests/lab/ZItem_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf183(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
}

} // namespace h2::impl
