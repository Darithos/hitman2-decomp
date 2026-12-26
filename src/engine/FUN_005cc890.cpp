// FUN_005cc890 -- 0x005CC890 -- red-black tree: rightmost node of the subtree of `node` (follow the right link [node+8] until it is the sentinel [this+8]).
//
//   uint32_t __thiscall FUN_005cc890(void* this, void* node);   // RET 4 (vtable entries 0x0065F5F8 / 0x0065F6DC / 0x0065F708); ECX read
//
//   nil = [this+8] ; while ([node+8] != nil) node = [node+8] ; return node ;
// EAX AT THE RET: the node, in full (a copy of the argument when its right link is already the sentinel).
// Verified in the function lab (tests/lab/FUN_005cc890.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc890(void* self, void* /*edx*/, uint32_t node) {
    const uint32_t nil = h2::rd<uint32_t>(self, 8);
    for (;;) {
        const uint32_t next = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), 8);
        if (next == nil) return node;
        node = next;
    }
}

} // namespace h2::impl
