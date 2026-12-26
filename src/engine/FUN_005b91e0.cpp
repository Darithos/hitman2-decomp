// FUN_005b91e0 -- 0x005B91E0 -- index of a node in the singly linked list at this+0x24 (link at node+0x30), or -1 when the node is not in the list.
//
//   uint32_t __thiscall FUN_005b91e0(void* this, void* a1);         // RET 4; vtable slot only (0x0065F5A4), no direct caller
//
//   i = 0 ; for (node = [this+0x24]; node; node = [node+0x30], ++i) if (node == a1) return i ;
//   return 0xFFFFFFFF ;                   // `or eax,-1`: all of EAX; also for an empty list
//
// Verified in the function lab (tests/lab/FUN_005b91e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b91e0(void* self, void* /*edx*/, void* a1) {
    const void* node = h2::rdp(self, 0x24);
    uint32_t i = 0;
    while (node) {
        if (node == a1) return i;
        node = h2::rdp(node, 0x30);
        ++i;
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
