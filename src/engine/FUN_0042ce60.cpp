// FUN_0042ce60 -- 0x0042CE60 -- constructor-like initialiser of a node of the doubly linked list whose head/tail globals are 0x006A8C6C (first node) and 0x006A8C70 (last node)
// (zboneparticle.cpp): stores arg1 at this+0, clears this+4/+0xC/+0x10/+0x14, arg2 at this+0x18, clears the byte this+0x1C, sets the WORD this+0x1D to (last->word+0x1D)+1 (0 for the
// first node), links the node behind the old last node (this+0x10 = last, last->+0x14 = this; when the list is empty the global 0x006A8C6C = this), makes it the new last node
// (0x006A8C70 = this) and stores arg7 / arg4 / arg5 / arg3 at the UNALIGNED dwords this+0x1F / +0x23 / +0x27 / +0x2B. arg6 is never read.
//
//   uint32_t __thiscall FUN_0042ce60(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1c; EAX = this (full)
//
// Convention from the asm: ECX is read first (`mov eax,ecx`), seven stack arguments, `ret 0x1c`. EAX = this at the only RET. The global 0x006A8C70 is read three times in the original
// (`mov edx,[0x6A8C70]` before the word, again for +0x10, again for the link): each read is kept. Globals through h2::g / h2::gset.
// Verified in the function lab (tests/lab/FUN_0042ce60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042ce60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t /*a6*/, uint32_t a7) {
    h2::wr<uint32_t>(self, 0x00, a1);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, a2);
    h2::wr<uint8_t>(self, 0x1C, 0);
    void* last = h2::gp(0x006A8C70);
    if (last != nullptr) {
        const uint16_t w = h2::rd<uint16_t>(last, 0x1D);
        h2::wr<uint16_t>(self, 0x1D, static_cast<uint16_t>(w + 1));
    } else {
        h2::wr<uint16_t>(self, 0x1D, 0);
    }
    h2::wr<uint32_t>(self, 0x10, h2::g<uint32_t>(0x006A8C70));
    h2::wr<uint32_t>(self, 0x14, 0u);
    last = h2::gp(0x006A8C70);
    if (last != nullptr) {
        h2::wr<uint32_t>(last, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    } else {
        h2::gset<uint32_t>(0x006A8C6C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    }
    h2::gset<uint32_t>(0x006A8C70, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(self, 0x1F, a7);
    h2::wr<uint32_t>(self, 0x23, a4);
    h2::wr<uint32_t>(self, 0x27, a5);
    h2::wr<uint32_t>(self, 0x2B, a3);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
