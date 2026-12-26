// FUN_005cc7b0 -- 0x005CC7B0 -- red-black tree (std::map-like, sentinel node) find: descend from `start` (or the root) comparing the signed key at node+0xC; returns the node or 0.
//
//   uint32_t __thiscall FUN_005cc7b0(void* this, int key, void* start);   // RET 8 (vtable entries 0x0065F5EC / 0x0065F6D0 / 0x0065F6FC, slot 2 of the three container classes; caller
//                                                                        // 0x005B9718 `call [vt+8]` with (key, 0)); ECX read
//   node = start ? start : [this+4] (root) ; nil = [this+8] (sentinel) ;
//   while (node != nil) { k = (int)[node+0xC] ; if (key == k) break ; node = (key < k) ? [node+4] : [node+8] ; }       // signed compare (jge)
//   return (node == nil) ? 0 : node ;                       // setz cl ; dec ecx ; and eax,ecx
// EAX AT THE RET: the node or 0, in full.
// Verified in the function lab (tests/lab/FUN_005cc7b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc7b0(void* self, void* /*edx*/, int32_t key, uint32_t start) {
    uint32_t node = (start != 0u) ? start : h2::rd<uint32_t>(self, 4);
    const uint32_t nil = h2::rd<uint32_t>(self, 8);
    while (node != nil) {
        void* const n = reinterpret_cast<void*>(static_cast<uintptr_t>(node));
        const int32_t k = h2::rd<int32_t>(n, 0xC);
        if (key == k) break;
        node = (key < k) ? h2::rd<uint32_t>(n, 4) : h2::rd<uint32_t>(n, 8);
    }
    return (node == nil) ? 0u : node;
}

} // namespace h2::impl
