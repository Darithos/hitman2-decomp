// FUN_005cc870 -- 0x005CC870 -- red-black tree: leftmost node of the subtree of `node` (follow the left link [node+4] until it is the sentinel [this+8]).
//
//   uint32_t __thiscall FUN_005cc870(void* this, void* node);   // RET 4 (vtable entries 0x0065F5F4 / 0x0065F6D8 / 0x0065F704; also the slot-4 target of FUN_005cc8b0's tail jump); ECX read
//
//   nil = [this+8] ; while ([node+4] != nil) node = [node+4] ; return node ;
// EAX AT THE RET: the node, in full (a copy of the argument when its left link is already the sentinel).
// Verified in the function lab (tests/lab/FUN_005cc870.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc870(void* self, void* /*edx*/, uint32_t node) {
    const uint32_t nil = h2::rd<uint32_t>(self, 8);
    for (;;) {
        const uint32_t next = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), 4);
        if (next == nil) return node;
        node = next;
    }
}

} // namespace h2::impl
