// FUN_0041bcb0 -- 0x0041BCB0 -- unlink a node from a doubly linked list whose head pointer lives at this+0xA04 (node: prev at +0xC, next at +0x10).
//
//   uint32_t __thiscall FUN_0041bcb0(void* this, void* node);     // RET 4 (callers 0x0041BCEA in FUN_0041BCE0 and 0x0041BBBF in ZWINOBJSPRITEHOLDER_vf027: `mov ecx,<list>; push node; call`)
//
//   prev = node->0xC ; next-of-node = node->0x10
//   if (prev) prev->0x10 = node->0x10;  else this->0xA04 = node->0x10;          // the node's next is read AFTER the store when prev aliases the node
//   next = node->0x10                   // re-read (a store through prev may have changed it)
//   if (next) { next->0xC = node->0xC; return node->0xC; }                      // EAX = the node's prev field, re-read
//   return node;                         // EAX = the node pointer (`mov eax,[esp+4]` at the entry, never overwritten on this path)
//
// EAX at the RET: the node pointer when it has no next, else the node's prev field. Reads and writes keep the original's order (the lab aliases prev with the node).
// Verified in the function lab (tests/lab/FUN_0041bcb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bcb0(void* self, void* /*edx*/, void* node) {
    void* const prev = h2::rdp(node, 0xC);
    if (prev) {
        h2::wr<uint32_t>(prev, 0x10, h2::rd<uint32_t>(node, 0x10));
    } else {
        h2::wr<uint32_t>(self, 0xA04, h2::rd<uint32_t>(node, 0x10));
    }
    void* const next = h2::rdp(node, 0x10);
    if (next) {
        const uint32_t p = h2::rd<uint32_t>(node, 0xC);
        h2::wr<uint32_t>(next, 0xC, p);
        return p;
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
}

} // namespace h2::impl
