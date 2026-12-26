// FUN_004c56d0 -- 0x004C56D0 -- link this node into its owner's list right after `prev` (cameracontrol.cpp, sorted camera link list of ZSortCameraList).
//
//   uint32_t __thiscall FUN_004c56d0(void* this, void* prev);   // RET 4; EAX = the node that now follows this (this[0xC]) when non-null, else the owner (this[0x10]); written on every path
//
// Node layout: +8 prev, +0xC next, +0x10 owner. Owner layout: +0x72 head, +0x76 tail.
//
//   this[8] = prev;
//   if (prev) { this[0xC] = prev[0xC]; prev[0xC] = this; }
//   else      { owner = this[0x10]; this[0xC] = owner[0x72]; owner[0x72] = this; }      // insert at the head
//   next = this[0xC];
//   if (next) { next[8] = this; return next; }
//   owner = this[0x10]; owner[0x76] = this; return owner;                               // new tail
//
// Verified in the function lab (tests/lab/FUN_004c56d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_004c56d0(void* self, void* /*edx*/, void* prev) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 8, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prev)));
    if (prev != nullptr) {
        const uint32_t n = rd<uint32_t>(prev, 0xC);
        wr<uint32_t>(self, 0xC, n);
        wr<uint32_t>(prev, 0xC, me);
    } else {
        void* owner = rdp(self, 0x10);
        const uint32_t h = rd<uint32_t>(owner, 0x72);
        wr<uint32_t>(self, 0xC, h);
        wr<uint32_t>(owner, 0x72, me);
    }
    void* next = rdp(self, 0xC);
    if (next != nullptr) {
        wr<uint32_t>(next, 8, me);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(next));
    }
    void* o2 = rdp(self, 0x10);
    wr<uint32_t>(o2, 0x76, me);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o2));
}

} // namespace h2::impl
