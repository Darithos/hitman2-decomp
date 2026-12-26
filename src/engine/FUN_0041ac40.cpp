// FUN_0041ac40 -- 0x0041AC40 -- vtable slot 50 (+0xC8) of the heap-wrapper classes (vtables 0x0063C078 / 0x0063C158): take the next handle index from the pool
// [this+4] (vtable slot 1, no arguments) and store `value` in the handle table at [this+0x28][pool->mask & index].
//
//   uint32_t __thiscall FUN_0041ac40(void* this, uint32_t value);      // RET 4; EAX = the pool's slot-1 result (the handle index), unchanged
//
//   idx = [this+4]->vf001();  pool = [this+4] (re-read);  mask = [pool+0x10];  tbl = [this+0x28];  tbl[mask & idx] = value;  return idx;
// The pool is the object made at 0x0041A86B (class ctor 0x005B0130, vtable 0x0065F244): its slot 1 is 0x005B0400 (plain RET; it writes ALL of EAX on both returns:
// `or eax,edx` / `mov eax,edi`), so the call needs no entryEax preload. Convention from the vtable data refs (ECX = this); the EAX at the RET is the slot-1 result.
// Verified in the function lab (tests/lab/FUN_0041ac40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041ac40(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t idx = h2::vcall<uint32_t>(rdp(self, 4), 1);
    const uint32_t mask = rd<uint32_t>(rdp(self, 4), 0x10);
    void* const tbl = rdp(self, 0x28);
    wr<uint32_t>(tbl, static_cast<uintptr_t>(mask & idx) * 4, value);
    return idx;
}

} // namespace h2::impl
