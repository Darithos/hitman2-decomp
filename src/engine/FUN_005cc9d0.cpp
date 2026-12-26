// FUN_005cc9d0 -- 0x005CC9D0 -- tree walk step of the zrunmatposanim.cpp node tree (a red-black style tree whose sentinel is the dword at this+8; node layout: +0 parent, +4 first child, +8 second child; vtable
// 0x0065F6F4 slot 9 points here): given a node, returns its first child when that is not the sentinel, else its second child when that is not the sentinel, else climbs the parent chain while the
// node is the second child (or the parent's second child is the sentinel / the node itself) and returns the next sibling found, or 0 when the root is reached.
//
//   uint32_t __thiscall FUN_005cc9d0(void* this, void* node);       // RET 4
//   EAX AT THE RET: a node pointer (the child / sibling found) or 0 (xor eax,eax); EAX is fully written on every path.
//
//   nil = [this+8];  eax = [node+4]; if (eax != nil) return eax;  eax = [node+8]; if (eax != nil) return eax;  eax = [node]; if (eax == nil) return 0;
//   loop: esi = [eax+8]; if (esi == nil || esi == node') { node' = eax; eax = [node']; if (eax != nil) continue; return 0; }  else return [[node']+8];
//
// pad 0x005CC9EC(4 bytes: `lea esp,[esp]`, loop alignment filler, executed once on the way into the loop): not reproduced in the C++ (reported).
// Convention from the asm (ECX read first, RET 4, one stack argument); no direct caller (vtable slot 9 of 0x0065F6F4 only).
// Verified in the function lab (tests/lab/FUN_005cc9d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc9d0(void* self, void* /*edx*/, void* node) {
    using h2::rd;
    const uint32_t nil = rd<uint32_t>(self, 8);
    uint32_t eax = rd<uint32_t>(node, 4);
    if (eax != nil) return eax;
    eax = rd<uint32_t>(node, 8);
    if (eax != nil) return eax;
    eax = rd<uint32_t>(node, 0);
    if (eax == nil) return 0u;
    uint32_t edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    for (;;) {
        const uint32_t esi = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 8);
        if (esi == nil || esi == edx) {
            edx = eax;
            eax = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(edx)), 0);
            if (eax != nil) continue;
            return 0u;
        }
        eax = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(edx)), 0);
        return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 8);
    }
}

} // namespace h2::impl
