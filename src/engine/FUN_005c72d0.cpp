// FUN_005c72d0 -- 0x005C72D0 -- (quadtree.cpp) free an empty quadtree node: when `this` (a node with parent id word[0], 4 child ids at +2..+8, and a dword at +0xC) has a parent and is completely
// empty, clear the parent's child slot that refers to it, recurse on the parent, and release the node with 0x005C1C00.
//
//   uint32_t __thiscall FUN_005c72d0(Node* this, Tree* tree);                  // RET 4 (the recursion at 0x005C733E is a direct call of this same function)
//
//   id = word[this+0] ; if (id == 0) return ;  if (dword[this+0xC] != 0) return ;  for (i = 0..3) if (word[this+2+2*i] != 0) return ;
//   parent = tree[0] + id * tree[0xC] ;                      (tree[0] = base, tree[0xC] = node stride)
//   for (i = 0..3) if (tree[0] + word[parent+2+2*i] * tree[0xC] == this) { word[parent+2+2*i] = 0 ; FUN_005c72d0(parent, tree) ; return 0x005C1C00(tree, this) ; }
//   (no match: return)
// EAX AT THE RET (every path): dx == 0 -> the CALLER's EAX (`entryEax`: hook stub passes it in EDX); [this+0xC] != 0 -> that dword; a child id != 0 -> the loop index (0..3); no match -> 4;
// match -> the result of 0x005C1C00 (__thiscall, 1 stack arg = this, RET 4, ECX = tree; it is entered with EAX = this: preload thunk below, the lab mock is a naked pass-through).
// The recursive call's EAX is overwritten by that last call, so it is a plain call. Verified in tests/lab/FUN_005c72d0.cpp. `lea ecx,[ecx]` at 0x005C72ED is alignment filler inside the loop head
// (pad 005C72ED(3 bytes), skipped).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = ecxv, EAX = eaxIn, one stack argument; callee RET 4: mov edx,fn ; call edx
__declspec(naked) uint32_t __stdcall FUN_005c72d0_CallEax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005c72d0(void* self, uint32_t entryEax, void* tree) {
    const uint32_t id = h2::rd<uint16_t>(self, 0);
    if (id == 0) return entryEax;
    const uint32_t d = h2::rd<uint32_t>(self, 0xc);
    if (d != 0) return d;
    for (uint32_t i = 0; i < 4; ++i)
        if (h2::rd<uint16_t>(self, 2 + 2 * i) != 0) return i;
    const uint32_t stride = h2::rd<uint32_t>(tree, 0xc);
    const uint32_t base = h2::rd<uint32_t>(tree, 0);
    const uint32_t parent = id * stride + base;
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    for (uint32_t i = 0; i < 4; ++i) {
        const uint32_t child = static_cast<uint32_t>(h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(parent)), 2 + 2 * i)) * stride + base;
        if (child == me) {
            void* const pp = reinterpret_cast<void*>(static_cast<uintptr_t>(parent));
            h2::wr<uint16_t>(pp, 2 + 2 * i, 0);
            h2::callThis<uint32_t>(0x005C72D0, pp, tree);
            return FUN_005c72d0_CallEax(h2::resolveCall(0x005C1C00), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tree)), me, me);
        }
    }
    return 4;
}

} // namespace h2::impl
