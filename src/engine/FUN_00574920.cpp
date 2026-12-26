// FUN_00574920 -- 0x00574920 -- tracklnk_hm2_if.cpp (module guess, census r1225; referenced only by the pointer immediate at 0x00570646; no direct
// caller): pops the top of a binary heap of object pointers: the heap is the vector {begin +0x76E, end +0x772, compare object byte +0x77A} of the
// object [this+0x1C]; the top element's object goes to 0x004029D0 (a delete: cdecl, 1 argument), then std::pop_heap: the last element is taken
// out, the hole at the root is moved down to a leaf along the larger child (inlined compare of the objects' first dwords, signed), the taken value
// is pushed back up with the predicate 0x00574A20 (`**a < **b`, signed; RET 8, ECX not read), and end -= 4.
//   uint32_t __thiscall FUN_00574920(void* this, uint32_t unused);   // RET 4; ECX is read first ([ecx+0x1C]); the stack argument is never read.
// EAX: begin (== end) when the heap is empty, else the new end.
// The compare object passed in ECX to 0x00574A20 (the address of a frame byte holding a copy of +0x77A) is not reproduced: 0x00574A20 never reads
// ECX (its first instructions write ECX from its arguments), and nothing else reads that byte.
// pad 0x0057497F (1 byte `nop`, executed) and 0x005749CA (6 bytes `lea ebx,[ebx]`, executed) are alignment filler, not reproduced.
// Verified in the function lab (tests/lab/FUN_00574920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00574920(void* self, void* /*edx*/, uint32_t /*unused*/) {
    uint8_t* v = (uint8_t*)h2::rdp(self, 0x1C) + 0x76E;
    const uint32_t b0 = h2::rd<uint32_t>(v, 0);
    if (b0 == h2::rd<uint32_t>(v, 4)) return b0;
    h2::callCdecl<uint32_t>(0x004029D0, *(uint32_t*)(uintptr_t)b0);
    (void)h2::rd<uint8_t>(v, 0xC);  // the compare object (copied to the frame by the original; only its address is passed on)
    uint32_t* f = (uint32_t*)h2::rdp(v, 0);
    uint32_t* l = (uint32_t*)h2::rdp(v, 4);
    uint32_t val = l[-1];
    l[-1] = f[0];
    const int n = ((int)((uint32_t)(uintptr_t)l - (uint32_t)(uintptr_t)f) - 4) >> 2;
    int hole = 0, child = 2;
    while (child < n) {
        if (*(int32_t*)(uintptr_t)f[child] < *(int32_t*)(uintptr_t)f[child - 1]) --child;
        f[hole] = f[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == n) {
        f[hole] = f[child - 1];
        hole = child - 1;
    }
    int parent = (hole - 1) / 2;
    while (hole > 0) {
        if ((h2::callStd<uint32_t>(0x00574A20, &f[parent], &val) & 0xFFu) == 0) break;
        f[hole] = f[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    f[hole] = val;
    const uint32_t ne = h2::rd<uint32_t>(v, 4) - 4u;
    h2::wr<uint32_t>(v, 4, ne);
    return ne;
}

} // namespace h2::impl
