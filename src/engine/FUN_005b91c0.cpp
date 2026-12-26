// FUN_005b91c0 -- 0x005B91C0 -- count the nodes of the singly linked list whose head pointer is at this+0x18 (link at node+8).
//
//   uint32_t __thiscall FUN_005b91c0(void* this);                   // plain RET, no stack argument; vtable slot only (0x0065F59C), no direct caller
//
//   n = 0 ; for (node = [this+0x18]; node; node = [node+8]) ++n ; return n ;         // `xor eax,eax` first: all of EAX is the count (0 for an empty list, no node is dereferenced then)
//
// Verified in the function lab (tests/lab/FUN_005b91c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b91c0(void* self, void* /*edx*/) {
    const void* node = h2::rdp(self, 0x18);
    uint32_t n = 0;
    while (node) {
        node = h2::rdp(node, 8);
        ++n;
    }
    return n;
}

} // namespace h2::impl
