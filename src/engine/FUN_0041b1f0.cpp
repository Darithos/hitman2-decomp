// FUN_0041b1f0 -- 0x0041B1F0 -- vtable slot 55 of the heap-wrapper classes (0x0063C154 / 0x0063C234): pop the head node of the list at [this+0x2C] (the node's link is at +4).
//
//   uint32_t __thiscall FUN_0041b1f0(void* this);                      // plain RET; EAX = 0 for an empty list, else the NEW head ([node+4], also stored in [this+0x2C])
//
//   head = [this+0x2C];  if (head == 0) return 0;  next = [head+4];  [this+0x2C] = next;  return next;
// Every path writes all of EAX (`mov eax,[ecx+0x2c]` / `mov eax,[eax+4]`). Convention: reads ECX, no stack arguments, vtable-only.
// Verified in the function lab (tests/lab/FUN_0041b1f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041b1f0(void* self, void* /*edx*/) {
    const uint32_t head = rd<uint32_t>(self, 0x2C);
    if (head == 0) return 0u;
    const uint32_t next = rd<uint32_t>(rdp(self, 0x2C), 4);
    wr<uint32_t>(self, 0x2C, next);
    return next;
}

} // namespace h2::impl
