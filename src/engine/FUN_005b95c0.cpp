// FUN_005b95c0 -- 0x005B95C0 (iozip.cpp) -- constructor / reset of a block allocator (object of 0xA140 bytes): constructs the two embedded
// red-black trees at this+0x1CC and this+0x1EA (ctor 0x005CCA20; the first one then gets the vtable 0x0065F5E4), stores the arguments, fills the
// table of 0x400 node pointers at this+0x4624 (nodes of 0x11 bytes from this+0x224) and the table of 0x300 node pointers at this+0x952C (nodes of
// 0x15 bytes from this+0x562C), and, unless size == -1, takes the caller's buffer as its first block: clears it, writes the block headers and files
// the free block (key = size - 0x30) in the size tree at this+0x1CC: a node with that key is looked up (slot 2); without one a node is taken from
// the free list this+0x34[--this->0x1C4] or from the tables (also inserted into the tree at this+0x1EA, slot 0) and inserted (slot 0); then the
// block is linked at the head of the node's list (node->0x11, block->0x10 / 0x14).
//
//   void* __thiscall FUN_005b95c0(Allocator* this, uint8_t* buf, uint32_t size, uint32_t a3);   // RET 0xC; EAX = this
//
// Virtual calls, slots from the stored vtables: this+0x1CC holds 0x0065F5E4 (stored here): slot 2 (+8) = 0x005CC7B0 find(key, 0) RET 8 (its
// result is the node; it writes all of EAX), slot 0 (+0) = 0x005CCA50 insert(node) RET 4. this+0x1EA holds 0x0065F6C8 (stored by 0x005CCA20):
// slot 0 = 0x005CCA50 insert(node) RET 4. 0x005CCA20 is __thiscall, plain RET.
// The original stores the node key also into its own argument slot [esp+0x18] (writes own arg slot; RET 0xC callee-pop, so nothing a caller
// can see). Its alignment filler `lea esp,[esp]` 005B9659 (7 bytes) and 005B968C (4 bytes), executed before the two loops, is not reproduced.
// Verified in the function lab (tests/lab/FUN_005b95c0.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005b95c0(void* self, void* /*edx*/, uint8_t* buf, uint32_t size, uint32_t a3) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005CCA20, s + 0x1CC);               // size tree ctor
    h2::wr<uint32_t>(s, 0x1CC, 0x0065F5E4u);
    h2::callThis<uint32_t>(0x005CCA20, s + 0x1EA);               // second tree ctor
    h2::wr<uint32_t>(s, 0xA13C, a3);
    h2::wr<uint32_t>(s, 0x218, 0xFFFFFFFFu);
    h2::wr<uint32_t>(s, 0x20F, 0xFFFFFFFFu);
    h2::wr<uint32_t>(s, 0x20B, 0);
    h2::wr<uint32_t>(s, 0xA134, (uint32_t)(uintptr_t)buf);
    h2::wr<uint32_t>(s, 0xA138, size);
    h2::wr<uint32_t>(s, 0x21C, 0);
    h2::wr<uint32_t>(s, 0x220, 0);
    h2::wr<uint8_t>(s, 0x217, 0);
    h2::wr<uint32_t>(s, 0x0, 0);
    h2::wr<uint32_t>(s, 0x4, size);
    h2::wr<uint32_t>(s, 0x1C8, 0);
    h2::wr<uint8_t>(s, 0x1E9, 0);
    h2::wr<uint32_t>(s, 0x1C4, 0);
    h2::wr<uint32_t>(s, 0x207, 0);
    for (uint32_t i = 0; i < 0x400; ++i) h2::wr<uint32_t>(s, 0x4624 + 4 * i, (uint32_t)(uintptr_t)(s + 0x224 + 0x11 * i));
    h2::wr<uint32_t>(s, 0x5624, 0);
    h2::wr<uint32_t>(s, 0x5628, 0x400);
    for (uint32_t i = 0; i < 0x300; ++i) h2::wr<uint32_t>(s, 0x952C + 4 * i, (uint32_t)(uintptr_t)(s + 0x562C + 0x15 * i));
    h2::wr<uint32_t>(s, 0xA12C, 0);
    h2::wr<uint32_t>(s, 0xA130, 0x300);
    h2::wr<uint32_t>(s, 0x213, 0x4210);
    if (size == 0xFFFFFFFFu) return self;

    h2::wr<uint32_t>(s, 0x20F, (uint32_t)(uintptr_t)buf);
    memset(buf, 0, size);
    h2::wr<uint32_t>(buf, 8, size);
    h2::wr<uint32_t>(buf, 0, 0);
    h2::wr<uint32_t>(buf, 4, 0);
    h2::wr<uint32_t>(s, 0x207, h2::rd<uint32_t>(s, 0x207) + 1);
    uint8_t* const blk = buf + 0x10;
    const uint32_t avail = size - 0x30;
    h2::wr<uint32_t>(blk, 8, avail);
    h2::wr<uint32_t>(blk, 0xC, 0);
    h2::wr<uint32_t>(blk, avail + 0x18, 0);
    h2::wr<uint32_t>(blk, avail + 0x1C, avail);
    const uint32_t key = h2::rd<uint32_t>(blk, 8);
    uint8_t* node = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(s + 0x1CC, 2, key, 0u)));   // find(key, 0)
    if (node == nullptr) {
        const uint32_t nfree = h2::rd<uint32_t>(s, 0x1C4);
        if (nfree != 0) {
            h2::wr<uint32_t>(s, 0x1C4, nfree - 1);
            node = static_cast<uint8_t*>(h2::rdp(s, 0x34 + 4 * (nfree - 1)));
        } else {
            const uint32_t i = h2::rd<uint32_t>(s, 0xA12C);
            node = static_cast<uint8_t*>(h2::rdp(s, 0x952C + 4 * i));
            h2::wr<uint32_t>(s, 0xA12C, i + 1);
            const uint32_t j = h2::rd<uint32_t>(s, 0x5624);
            void* const entry = h2::rdp(s, 0x4624 + 4 * j);
            h2::wr<uint32_t>(s, 0x5624, j + 1);
            h2::wr<uint32_t>(entry, 0xC, (uint32_t)(uintptr_t)node);
            h2::vcall<uint32_t>(s + 0x1EA, 0, entry);                 // insert(entry)
        }
        h2::wr<uint32_t>(node, 0xC, key);
        h2::wr<uint32_t>(node, 0x11, 0);
        h2::vcall<uint32_t>(s + 0x1CC, 0, (void*)node);               // insert(node)
    }
    h2::wr<uint32_t>(blk, 0x10, 0);
    h2::wr<uint32_t>(blk, 0x14, h2::rd<uint32_t>(node, 0x11));
    h2::wr<uint32_t>(node, 0x11, (uint32_t)(uintptr_t)blk);
    void* const next = h2::rdp(blk, 0x14);
    if (next != nullptr) h2::wr<uint32_t>(next, 0x10, (uint32_t)(uintptr_t)blk);
    return self;
}

} // namespace h2::impl
