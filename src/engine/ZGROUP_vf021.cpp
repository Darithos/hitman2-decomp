// ZGROUP vtable slot 21 -- 0x00441540 -- advance a tree iterator: `*cur` is the current node, it is replaced by the next one (0 at the end).
// 
//   uint32_t __thiscall ZGROUP_vf021(ZGROUP* this, ZGEOM** cur);             // RET 4; EAX = see below (callers use it)
//
// Node fields: +0x50 next sibling, +0x54 attached object (its +0x0C -> class record whose dword +0x23 holds flags; its +0x50 = alternative next),
// +0x60 first child. this->+0x08 is the root / end marker, this->+0x4C a "skip the end test" flag.
//   if (this->+0x4C == 0 && *cur == this->+0x08) { *cur = 0; return; }
//   flags = node->+0x54 ? node->+0x54->+0x0C->+0x23 : 0x200002;   if (flags & 0x100000) and node->+0x54->+0x50 != 0 -> *cur = that, done.
//   loop: n = *cur; if (n->+0x60) { *cur = n->+0x60; return; }  *cur = n->+0x50;  if (*cur == this->+0x08) { *cur = 0; return; }  if (*cur == 0) return; repeat.
//
// EAX at return (the original leaves it and callers read it): the value just stored into *cur, i.e. the new node (alt / child / next sibling, 0 when the
// sibling is 0); on the "reached the end marker" paths (*cur = 0 is stored) EAX is the old *cur / the sibling, which equals this->+0x08.
// Verified in the function lab (tests/lab/ZGROUP_vf021.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf021(void* self, void* /*edx*/, void* cur) {
    if (rd<uint32_t>(self, 0x4C) == 0) {
        const uint32_t old = rd<uint32_t>(cur, 0);
        if (old == rd<uint32_t>(self, 0x08)) {
            wr<uint32_t>(cur, 0, 0);
            return old;
        }
    }
    void* node = rdp(cur, 0);
    void* attached = rdp(node, 0x54);
    const uint32_t kind = attached ? rd<uint32_t>(rdp(attached, 0x0C), 0x23) : 0x200002u;
    if (kind & 0x100000u) {
        const uint32_t alt = rd<uint32_t>(rdp(rdp(cur, 0), 0x54), 0x50);
        if (alt != 0) {
            wr<uint32_t>(cur, 0, alt);
            return alt;
        }
    }
    for (;;) {
        node = rdp(cur, 0);
        const uint32_t child = rd<uint32_t>(node, 0x60);
        if (child != 0) {
            wr<uint32_t>(cur, 0, child);
            return child;
        }
        const uint32_t next = rd<uint32_t>(node, 0x50);
        wr<uint32_t>(cur, 0, next);
        if (next == rd<uint32_t>(self, 0x08)) {
            wr<uint32_t>(cur, 0, 0);
            return next;
        }
        if (next == 0) return 0;
    }
}

} // namespace h2::impl
