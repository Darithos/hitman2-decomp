// FUN_0041bc20 -- 0x0041BC20 -- insert the node `node` into the doubly linked list whose head is [this+0xA04]: after `prev` when prev != 0, else append at the tail.
//
//   uint32_t __thiscall FUN_0041bc20(void* this, void* prev, void* node);   // RET 8 (convention from the asm: ECX read first, two stack arguments)
//
//   node links: +0xC = previous, +0x10 = next.
//   if (prev == 0) {
//       t = [this+0xA04];
//       if (t == 0) { [node+0xC] = 0 ; [node+0x10] = 0 ; [this+0xA04] = node ; return node ; }
//       while ([t+0x10] != 0) t = [t+0x10] ;                                    // walk to the tail
//       [node+0xC] = t ; [node+0x10] = 0 ; [t+0x10] = node ; return t ;         // EAX = the old tail
//   }
//   p = [prev+0xC] ; [node+0x10] = prev ; [node+0xC] = p ;
//   if (p != 0) [p+0x10] = node ; else [this+0xA04] = node ;
//   n = [node+0x10] ;                                                           // RE-READ (equals prev unless node == prev aliases)
//   if (n != 0) [n+0xC] = node ;
//   return node ;
//
// EAX at every RET is a pointer (the tail, or `node`), written in full. Padding inside the size: pad 0041BC39(7 bytes, `lea esp,[esp]`, executed by the original on the loop path; not reproduced).
// Verified in the function lab (tests/lab/FUN_0041bc20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bc20(void* self, void* /*edx*/, void* prev, void* node) {
    if (prev == nullptr) {
        void* t = h2::rdp(self, 0xA04);
        if (t == nullptr) {
            h2::wr<uint32_t>(node, 0xC, 0u);
            h2::wr<uint32_t>(node, 0x10, 0u);
            h2::wr<uint32_t>(self, 0xA04, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
        }
        for (void* n = h2::rdp(t, 0x10); n != nullptr; n = h2::rdp(t, 0x10)) t = n;
        h2::wr<uint32_t>(node, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t)));
        h2::wr<uint32_t>(node, 0x10, 0u);
        h2::wr<uint32_t>(t, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t));
    }
    void* p = h2::rdp(prev, 0xC);
    const uint32_t nodeV = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    h2::wr<uint32_t>(node, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prev)));
    h2::wr<uint32_t>(node, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
    if (p != nullptr) h2::wr<uint32_t>(p, 0x10, nodeV);
    else h2::wr<uint32_t>(self, 0xA04, nodeV);
    void* n = h2::rdp(node, 0x10);
    if (n != nullptr) h2::wr<uint32_t>(n, 0xC, nodeV);
    return nodeV;
}

} // namespace h2::impl
