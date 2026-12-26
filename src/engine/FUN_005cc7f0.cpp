// FUN_005cc7f0 -- 0x005CC7F0 -- (zrunmatposanim.cpp) tree search step: find the node for the signed key a1 starting at node a2 (or the root [this+4] when a2 is null), using the virtual
// lookup slot 3 of `this` to descend. Node layout as FUN_005cc740: +4 left, +8 right, +0xC signed key; [this+8] = the nil/end node.
//
//   void* __thiscall FUN_005cc7f0(void* this, int32_t key, void* node);    // RET 8; EAX = the result node pointer or 0, in full (see below)
//
//   if (!node) { node = [this+4]; if (!node) return 0; }
//   c = node.key;
//   if (c > key) {                                       // signed
//       l = node.left;
//       if (l) { r = this.vf3(key, l);  if (r && key <= r.key) return r; }     // call [vt+0xC], two stack arguments (key, l); EAX at the call = l
//       return (node == [this+8]) ? 0 : node;            // xor eax,eax ; cmp ; setz al ; dec eax ; and eax,edi
//   }
//   if (c == key) return (node == [this+8]) ? 0 : node;
//   rt = node.right;                                     // c < key
//   if (!rt) return 0;
//   r = this.vf3(key, rt);                               // EAX at the call = the vtable pointer ([esi])
//   return (r && key <= r.key) ? r : 0;
//
// Callee-EAX rule: the slot-3 result reaches EAX, and EAX at the two calls differs (left child / the vtable pointer), so both calls go through naked preload thunks.
// Slot: 0xC/4 = 3 of `this` (its own class: vtable not stored in this function): receiver = this class, slot 3 pops 2 here; the central audit decides (wide set [0,1,2,3,4,5,7]).
// Verified in the function lab (tests/lab/FUN_005cc7f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = [this], push node, push key, call [edx+0xC]
__declspec(naked) uint32_t __stdcall FUN_005cc7f0_Call3(void* /*self*/, uint32_t /*eaxIn*/, int32_t /*key*/, void* /*node*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0xC]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005cc7f0(void* self, void* /*edx*/, int32_t key, void* node) {
    uint32_t cur = (uint32_t)(uintptr_t)node;
    if (cur == 0) {
        cur = h2::rd<uint32_t>(self, 4);
        if (cur == 0) return 0u;
    }
    const int32_t c = h2::rd<int32_t>(reinterpret_cast<void*>(cur), 0xC);
    if (c > key) {
        const uint32_t left = h2::rd<uint32_t>(reinterpret_cast<void*>(cur), 4);
        if (left != 0) {
            const uint32_t r = FUN_005cc7f0_Call3(self, left, key, reinterpret_cast<void*>(left));
            if (r != 0 && key <= h2::rd<int32_t>(reinterpret_cast<void*>(r), 0xC)) return r;
        }
        return cur == h2::rd<uint32_t>(self, 8) ? 0u : cur;
    }
    if (c == key) return cur == h2::rd<uint32_t>(self, 8) ? 0u : cur;
    const uint32_t right = h2::rd<uint32_t>(reinterpret_cast<void*>(cur), 8);
    if (right == 0) return 0u;
    const uint32_t r = FUN_005cc7f0_Call3(self, h2::rd<uint32_t>(self, 0), key, reinterpret_cast<void*>(right));
    if (r != 0 && key <= h2::rd<int32_t>(reinterpret_cast<void*>(r), 0xC)) return r;
    return 0u;
}

} // namespace h2::impl
