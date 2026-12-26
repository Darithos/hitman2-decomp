// FUN_005b9240 -- 0x005B9240 -- find the first node of the singly linked list at this+0x24 (link at node+0x30) whose field +0x20 equals a1; 0 when there is none.
//
//   void* __thiscall FUN_005b9240(void* this, uint32_t a1);         // RET 4; vtable slot only (0x0065F5A0), no direct caller
//
//   for (node = [this+0x24]; node; node = [node+0x30]) if ([node+0x20] == a1) return node ;
//   return 0 ;                            // `xor eax,eax`: all of EAX; also for an empty list
//
// Verified in the function lab (tests/lab/FUN_005b9240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005b9240(void* self, void* /*edx*/, uint32_t a1) {
    void* node = h2::rdp(self, 0x24);
    while (node) {
        if (h2::rd<uint32_t>(node, 0x20) == a1) return node;
        node = h2::rdp(node, 0x30);
    }
    return nullptr;
}

} // namespace h2::impl
