// FUN_004a0e00 -- 0x004A0E00 -- append a node to the doubly linked list owned by this (a "page list"): node->owner = this, node->next = 0, node->prev = old tail, old tail->next = node,
// tail = node, count++, then recompute the page count with 0x004A0DD0.
// Direct callers: FUN_004a0890 0x004A08AD and 0x004A0931 (the second one: `mov ecx,[..] ; call` with the node pushed earlier).
//
//   int __thiscall FUN_004a0e00(void* this, void* node);     // RET 4; EAX = the result of 0x004A0DD0 (that callee writes ALL of EAX on every path: `mov eax,[ecx+8]` / `idiv`)
//
//   if (this->count (+8) == 0) this->head (+0x18) = node;     // `mov eax,[ecx+8] ; test eax,eax ; mov eax,[esp+4] ; jnz ; mov [ecx+0x18],eax`
//   node->owner (+0x14) = this;
//   node->next  (+0x0C) = 0;
//   node->prev  (+0x10) = this->tail (+0x14);                 // first read of this+0x14
//   t = this->tail (+0x14);                                   // read AGAIN after the stores (node may alias this)
//   if (t) t->next (+0x0C) = node;
//   this->tail (+0x14) = node;
//   this->count (+8)++;                                       // `inc dword ptr [ecx+8]`: a read-modify-write after the stores above
//   return 0x004A0DD0(this);                                  // __thiscall, no stack argument, plain RET; its result is returned
// Verified in the function lab (tests/lab/FUN_004a0e00.cpp), including the aliasing cases node == this and node == this+4. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a0e00(void* self, void* /*edx*/, void* node) {
    const uint32_t count = h2::rd<uint32_t>(self, 8);
    if (count == 0u) h2::wr<void*>(self, 0x18, node);
    h2::wr<uint32_t>(node, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(node, 0x0C, 0u);
    h2::wr<uint32_t>(node, 0x10, h2::rd<uint32_t>(self, 0x14));
    void* const tail = h2::rdp(self, 0x14);
    if (tail) h2::wr<uint32_t>(tail, 0x0C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
    h2::wr<uint32_t>(self, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) + 1u);
    return h2::callThis<uint32_t>(0x004A0DD0, self);
}

} // namespace h2::impl
