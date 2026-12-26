// ZWINOBJSPRITEHOLDER vtable slot 28 -- 0x0041BBE0 -- find the node with a given key in the singly linked list headed at this->+0xA04.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf028(ZWINOBJSPRITEHOLDER* this, uint32_t key);   // RET 4, node pointer or 0
//
// Node: key dword at +0x00, next pointer at +0x10. Returns the first node whose key equals the argument, or 0.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf028.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf028(void* self, void* /*edx*/, uint32_t key) {
    for (void* node = rdp(self, 0xA04); node; node = rdp(node, 0x10))
        if (rd<uint32_t>(node, 0x00) == key) return node;
    return nullptr;
}

} // namespace h2::impl
