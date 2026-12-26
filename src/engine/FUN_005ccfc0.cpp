// FUN_005ccfc0 -- 0x005CCFC0 -- erase a node of the red-black tree container (class with vtable 0x0065F6F4, slot 1): unlink it (0x005CCE50) and hand it back to the allocator at this+0x1D.
//
//   uint32_t __thiscall FUN_005ccfc0(void* this, void* node);   // RET 4 (vtable-only: 0x0065F6F8, no direct caller); ECX read (ESI = this)
//
//   a   = [this+0x1D] ; vt = [a] ;                   // the allocator's vtable pointer is read FIRST and kept in EDI
//   r   = FUN_005cce50(this, node) ;                 // thiscall, RET 4, ECX = this (unlinks the node, returns the following node)
//   a2  = [this+0x1D] ;                              // the allocator pointer is RE-READ after the call
//   ((void(__thiscall*)(void*, uint32_t))[vt+0x20])(a2, r) ;      // slot 8 of the allocator's (cached) vtable, one stack argument (RET 4 assumed: see the lab test)
//   return 0 ;
// EAX AT THE RET: `xor eax,eax` = 0 in full.
// Verified in the function lab (tests/lab/FUN_005ccfc0.cpp; 0x005CCE50 is mocked, its mock also swaps [this+0x1D] / the allocator's vtable to show the re-read and the cached vtable). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ccfc0(void* self, void* /*edx*/, uint32_t node) {
    void* const alloc = h2::rdp(self, 0x1D);
    void* const vt = h2::rdp(alloc, 0);                                           // EDI
    const uint32_t r = h2::callThis<uint32_t>(0x005CCE50, self, node);
    void* const alloc2 = h2::rdp(self, 0x1D);
    typedef void(__thiscall * Fn)(void*, uint32_t);
    reinterpret_cast<Fn>(static_cast<uintptr_t>(h2::rd<uint32_t>(vt, 0x20)))(alloc2, r);
    return 0u;
}

} // namespace h2::impl
