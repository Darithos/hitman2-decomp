// ZGROUP vtable slot 145 -- 0x004405F0 -- count the nodes of the singly linked chain that starts at this->+0x08 (next pointer at +0x50).
// 
//   int __thiscall ZGROUP_vf145(ZGROUP* this);                               // RET
//
// Verified in the function lab (tests/lab/ZGROUP_vf145.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf145(void* self, void* /*edx*/) {
    uint32_t n = 0;
    for (void* node = rdp(self, 0x08); node; node = rdp(node, 0x50)) ++n;
    return n;
}

} // namespace h2::impl
