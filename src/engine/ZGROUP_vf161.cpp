// ZGROUP vtable slot 161 -- 0x00441640 -- advance a tree-walk cursor: *cursor = the next node (descend into a node's children, else next sibling, else climb to the parent).
//
//   uint32_t __thiscall ZGROUP_vf161(ZGROUP* this, uint32_t* cursor);     // RET 4; EAX = see the table below; writes *cursor
//
// node = *cursor;  root = this->0x08;  child link = node->0x50 (parent when walking up), sibling link = node->0x60.
//   this->0x4C == 0 && node == root                         -> *cursor = 0;  EAX = node (== root)
//   flags = node->0x54 ? *(uint32_t*)(node->0x54->0x0C + 0x23) : 0x200002;
//   if (flags & 0x100000) {
//       if (node == root || (AL of 0x005BDB40(ECX = node, 0x100021) == 0)) {
//           c = *(*cursor)->0x54->0x50;                     // *cursor re-read after the call
//           if (c != 0) { *cursor = c; return c; }          // EAX = c
//       }
//   }
//   loop: n = *cursor;
//         if (n->0x60 != 0) { *cursor = n->0x60; return n; }                 // EAX = the OLD node
//         n = n->0x50; *cursor = n;
//         if (n == root) { *cursor = 0; return n; }                          // EAX = n (== root)
//         if (n == 0) return 0;                                              // EAX = 0, *cursor = 0
//         (else loop)
// EAX is whatever is left in the register at each RET (listed above); the original is not void. The 0x005BDB40 result only matters through AL.
// Verified in the function lab (tests/lab/ZGROUP_vf161.cpp), full EAX compared; the mock of 0x005BDB40 rewrites *cursor to prove the re-reads. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf161(void* self, void* /*edx*/, void* cursor) {
    uint32_t eax = rd<uint32_t>(self, 0x4C);
    if (eax == 0) {
        eax = rd<uint32_t>(cursor, 0);
        if (eax == rd<uint32_t>(self, 0x08)) {
            wr<uint32_t>(cursor, 0, 0u);
            return eax;
        }
    }
    const uint32_t node = rd<uint32_t>(cursor, 0);
    uint32_t flags;
    const uint32_t info = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(node)), 0x54);
    if (info != 0) {
        const uint32_t cls = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(info)), 0x0C);
        flags = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cls)), 0x23);
    } else {
        flags = 0x200002u;
    }
    if ((flags & 0x100000u) != 0) {
        bool tryDescend = true;
        if (node != rd<uint32_t>(self, 0x08)) {
            const uint32_t al = h2::callThis<uint32_t>(0x005BDB40, reinterpret_cast<void*>(static_cast<uintptr_t>(node)), 0x100021u);
            if ((al & 0xFFu) != 0) tryDescend = false;
        }
        if (tryDescend) {
            const uint32_t cur = rd<uint32_t>(cursor, 0);
            const uint32_t inf = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), 0x54);
            eax = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(inf)), 0x50);
            if (eax != 0) {
                wr<uint32_t>(cursor, 0, eax);
                return eax;
            }
        }
    }
    for (;;) {
        eax = rd<uint32_t>(cursor, 0);
        const uint32_t sibling = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0x60);
        if (sibling != 0) {
            const uint32_t again = rd<uint32_t>(cursor, 0);
            const uint32_t next = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(again)), 0x60);
            wr<uint32_t>(cursor, 0, next);
            return eax;
        }
        eax = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0x50);
        wr<uint32_t>(cursor, 0, eax);
        if (eax == rd<uint32_t>(self, 0x08)) {
            wr<uint32_t>(cursor, 0, 0u);
            return eax;
        }
        if (eax == 0) return 0u;
    }
}

} // namespace h2::impl
