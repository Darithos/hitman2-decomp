// FUN_005ae860 -- 0x005AE860 -- zlist.cpp: pooled list insert (a node = 0x10-byte header + [this+0x0C] & 0x7FFFFFFF elements of [this+0x18] dwords each). Counts the call in [this+0x14]; when the
// allocator object [this+0x1C] answers vf5() == 0 a fresh node is made (vf26 of this, the node allocator), linked after the old tail [this+4] and its elements are constructed with
// vf1(elem) of the allocator, the node pointer stored in the LAST dword of each element. Then the slot of the new item is chosen: a1 itself, or, when the allocator exists and
// vf18(&local) leaves a non-zero first dword, the element returned by vf20(&local) (after vf17(&local)). The node that owns the slot (last dword of the element) gets its use count
// [node+8] incremented, the element's first dword is set to a1, and the address of the element's SECOND dword is returned.
//
//   uint32_t __thiscall FUN_005ae860(void* this, uint32_t a1);   // RET 4; EAX = element + 4
//   fields: [0x04] tail node, [0x0C] element count (bit 31 flag), [0x14] insert counter, [0x18] element size in dwords, [0x1C] allocator object (may be null).
//   vtable slots: this vf26 (+0x68, no args, returns the node) from the vtable the object carries; allocator vf5 (+0x14, no stack args: the `push edi` before it is the prologue save),
//   vf1 (+4, 1 arg = element pointer), vf18 (+0x48), vf20 (+0x50), vf17 (+0x44): 1 arg = address of a 12-byte local (the stack buffer room is the original's `sub esp,0xC`).
// receiver unknown slots 1 / 5 / 17 / 18 / 20 (allocator object type not identified), slot 26 on this. The results of vf5 / vf26 are only tested / used as pointers (not returned), so no EAX preload.
// Verified in the function lab (tests/lab/FUN_005ae860.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ae860(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t counter = h2::rd<uint32_t>(self, 0x14);
    void* const alloc = h2::rdp(self, 0x1C);
    h2::wr<uint32_t>(self, 0x14, counter + 1);
    if (h2::vcall<uint32_t>(alloc, 5) == 0) {
        void* const node = h2::vcall<void*>(self, 26);
        h2::wr<uint32_t>(node, 0, 0u);
        h2::wr<uint32_t>(node, 4, h2::rd<uint32_t>(self, 4));
        h2::wr<uint32_t>(node, 8, 0u);
        void* const tail = h2::rdp(self, 4);
        if (tail) h2::wr<uint32_t>(tail, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        uint32_t n = h2::rd<uint32_t>(self, 0xC) & 0x7FFFFFFFu;
        h2::wr<uint32_t>(self, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
        uint32_t elem = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)) + 0x10;
        if (n != 0) {
            do {
                h2::vcall<uint32_t>(h2::rdp(self, 0x1C), 1, elem);
                --n;
                h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(elem)), h2::rd<uint32_t>(self, 0x18) * 4 - 4,
                                 static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
                elem += h2::rd<uint32_t>(self, 0x18) * 4;
            } while (n != 0);
        }
    }
    uint32_t pick = a1;
    void* alloc2 = h2::rdp(self, 0x1C);
    if (alloc2) {
        uint32_t local[3];
        h2::vcall<uint32_t>(alloc2, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(local)));
        const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x1C), 20, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(local)));
        if (local[0] != 0) {
            void* const alloc3 = h2::rdp(self, 0x1C);
            pick = r;
            h2::vcall<uint32_t>(alloc3, 17, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(local)));
        }
    }
    const void* const element = reinterpret_cast<const void*>(static_cast<uintptr_t>(pick));
    void* const owner = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(element, h2::rd<uint32_t>(self, 0x18) * 4 - 4)));
    const uint32_t uses = h2::rd<uint32_t>(owner, 8);
    h2::wr<uint32_t>(owner, 8, uses + 1);
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(pick)), 0, a1);
    return pick + 4;
}

} // namespace h2::impl
