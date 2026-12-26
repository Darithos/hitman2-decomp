// FUN_005cc740 -- 0x005CC740 -- (zrunmatposanim.cpp) binary-search-tree insert position of a node (an STL-style tree: this+4 = root, this+8 = the nil node; node: +0 parent, +4 left, +8 right,
// +0xC signed key). Initialises the new node's three links to nil, walks down from the root comparing the node's key with each visited node's key (signed: key < visited -> left, else right),
// stores the parent link in the node and hangs the node on the proper side of its parent (or makes it the root when the tree was empty). No rebalancing here.
//
//   uint32_t __thiscall FUN_005cc740(void* this, void* node);    // RET 4; EAX = the nil node pointer ([this+8] as read at the top, in EDI) on every path, in full
//
//   nil = [this+8]; node.left = node.right = node.parent = nil (three separate reads of [this+8]);
//   cur = root = [this+4]; parent = nil;
//   if (cur != nil) { key = node.key; do { parent = cur; cur = (key < cur.key) ? cur.left : cur.right; } while (cur != nil); }    // jge = signed
//   node.parent = parent;
//   if (parent == [this+8]) { [this+4] = node; return nil; }
//   if (node.key < parent.key) parent.left = node; else parent.right = node;
//
// Convention from the asm: ECX = this, one stack argument, RET 4. The callers are the tree's insert routines (no direct caller check made; vtable-less helper). No calls, no globals.
// Verified in the function lab (tests/lab/FUN_005cc740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc740(void* self, void* /*edx*/, void* node) {
    h2::wr<uint32_t>(node, 4, h2::rd<uint32_t>(self, 8));
    h2::wr<uint32_t>(node, 8, h2::rd<uint32_t>(self, 8));
    h2::wr<uint32_t>(node, 0, h2::rd<uint32_t>(self, 8));
    uint32_t cur = h2::rd<uint32_t>(self, 4);
    const uint32_t nil = h2::rd<uint32_t>(self, 8);
    uint32_t parent = nil;
    if (cur != nil) {
        const int32_t key = h2::rd<int32_t>(node, 0xC);
        do {
            parent = cur;
            if (key < h2::rd<int32_t>(reinterpret_cast<void*>(cur), 0xC)) cur = h2::rd<uint32_t>(reinterpret_cast<void*>(cur), 4);
            else cur = h2::rd<uint32_t>(reinterpret_cast<void*>(cur), 8);
        } while (cur != nil);
    }
    h2::wr<uint32_t>(node, 0, parent);
    if (parent == h2::rd<uint32_t>(self, 8)) {
        h2::wr<uint32_t>(self, 4, (uint32_t)(uintptr_t)node);
        return nil;
    }
    void* const p = reinterpret_cast<void*>(parent);
    if (h2::rd<int32_t>(node, 0xC) < h2::rd<int32_t>(p, 0xC)) h2::wr<uint32_t>(p, 4, (uint32_t)(uintptr_t)node);
    else h2::wr<uint32_t>(p, 8, (uint32_t)(uintptr_t)node);
    return nil;
}

} // namespace h2::impl
