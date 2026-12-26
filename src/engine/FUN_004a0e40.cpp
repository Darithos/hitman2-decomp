// FUN_004a0e40 -- 0x004A0E40 -- unlink a node from the doubly linked list of a list object (rangenotify.cpp) and update its head/tail/count, then recompute 0x004A0DD0.
//
//   uint32_t __thiscall FUN_004a0e40(void* this, void* node);   // RET 4; EAX = the result of 0x004A0DD0 (writes EAX on every path)
//
//   prev = node->0x0C; next = node->0x10;                          // node: +0x0C = previous, +0x10 = next
//   if (prev == 0) this->0x14 = node->0x10; else prev->0x10 = node->0x10;     // 0x14 = first
//   if (node->0x10 != 0) node->0x10->0x0C = node->0x0C;
//   if (this->0x18 == node) { this->0x18 = node->0x10; if (this->0x18 == 0) this->0x18 = this->0x14; }   // 0x18 = current
//   this->0x08 -= 1;                                                // count
//   return 0x004A0DD0(this);                                        // __thiscall, no stack argument, plain RET; every path of it writes EAX (mov eax,[ecx+8] / idiv result)
//
// No direct caller found (vtable slot / other). Verified in the function lab (tests/lab/FUN_004a0e40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a0e40(void* self, void* /*edx*/, void* node) {
    void* const prev = h2::rdp(node, 0x0C);
    if (prev == nullptr) {
        h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(node, 0x10));
    } else {
        h2::wr<uint32_t>(prev, 0x10, h2::rd<uint32_t>(node, 0x10));
    }
    void* const next = h2::rdp(node, 0x10);
    if (next != nullptr) {
        h2::wr<uint32_t>(next, 0x0C, h2::rd<uint32_t>(node, 0x0C));
    }
    if (h2::rdp(self, 0x18) == node) {
        const uint32_t n = h2::rd<uint32_t>(node, 0x10);
        h2::wr<uint32_t>(self, 0x18, n);
        if (n == 0) h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(self, 0x14));
    }
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) - 1u);
    return h2::callThis<uint32_t>(0x004A0DD0, self);
}

} // namespace h2::impl
