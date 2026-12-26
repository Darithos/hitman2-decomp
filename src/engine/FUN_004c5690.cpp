// FUN_004c5690 -- 0x004C5690 -- unlink this node from its owner's doubly linked list (cameracontrol.cpp, the sorted camera link list of ZSortCameraList; reached through the tail thunk 0x004C5830).
//
//   uint32_t __thiscall FUN_004c5690(void* this);   // plain RET, no stack argument; EAX = [this+0xC] (next) when next != 0, else [this+8] (prev); written on every path (all of EAX)
//
// Node layout: +8 prev, +0xC next, +0x10 owner. Owner layout: +0x72 head, +0x76 tail, +0x7A cursor.
//
//   owner = this[0x10];  if (owner[0x7A] == this) owner[0x7A] = this[0xC];        // the cursor moves to the next node
//   prev = this[8];  edx = this[0xC];
//   if (prev) prev[0xC] = edx;  else this[0x10][0x72] = edx;                        // owner re-read from this[0x10]
//   next = this[0xC];                                                               // re-read
//   if (next) { next[8] = this[8]; return next; }
//   this[0x10][0x76] = this[8];  return this[8];                                    // new tail = prev
//
// Memory accesses keep the original's order (this[0xC] is read twice, this[0x10] three times). Verified in the function lab (tests/lab/FUN_004c5690.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_004c5690(void* self, void* /*edx*/) {
    void* owner = rdp(self, 0x10);
    if (rd<uint32_t>(owner, 0x7A) == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self))) {
        const uint32_t n = rd<uint32_t>(self, 0xC);
        wr<uint32_t>(owner, 0x7A, n);
    }
    void* prev = rdp(self, 8);
    const uint32_t edx = rd<uint32_t>(self, 0xC);
    if (prev != nullptr) {
        wr<uint32_t>(prev, 0xC, edx);
    } else {
        void* o2 = rdp(self, 0x10);
        wr<uint32_t>(o2, 0x72, edx);
    }
    void* next = rdp(self, 0xC);
    if (next != nullptr) {
        const uint32_t p = rd<uint32_t>(self, 8);
        wr<uint32_t>(next, 8, p);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(next));
    }
    void* o3 = rdp(self, 0x10);
    const uint32_t p2 = rd<uint32_t>(self, 8);
    wr<uint32_t>(o3, 0x76, p2);
    return p2;
}

} // namespace h2::impl
