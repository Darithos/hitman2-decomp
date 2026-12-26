// ZItemTemplate vtable slot 190 -- 0x00473190 -- tail call of virtual slot 144 with the string constant 0x006872D4 and 0.
//
//   uint32_t __thiscall ZItemTemplate_vf190(ZItemTemplate* this);            // RET; whatever slot 144 returns is returned unchanged
//
// return vcall(this, slot 144, (const char*)0x006872D4, 0).
// Verified in the function lab (tests/lab/ZItemTemplate_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf190(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 144, reinterpret_cast<const void*>(0x006872D4), 0u);
}

} // namespace h2::impl
