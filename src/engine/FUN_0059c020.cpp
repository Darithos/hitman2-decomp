// FUN_0059c020 -- 0x0059C020 -- (timeslicing.h) construct a record: store the vtable 0x0065E8C4 and copy two 3-dword vectors (12 bytes each) from the arguments.
//
//   void* __thiscall FUN_0059c020(void* this, const void* p, const void* q);      // RET 8; EAX = this (`mov eax,ecx` first, never rewritten, all of EAX)
//
//   [this+0x00] = 0x0065E8C4;                                   // vtable of the record class (stored here: it is the real vtable start for any slot number)
//   [this+0x04] = p[0]; [this+0x08] = p[1]; [this+0x0C] = p[2];
//   [this+0x10] = q[0]; [this+0x14] = q[1]; [this+0x18] = q[2];  // each read just before its store, in this order
//   return this;
//
// Verified in the function lab (tests/lab/FUN_0059c020.cpp), including overlapping source/destination cases. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

void* __fastcall FUN_0059c020(void* self, void* /*edx*/, const void* p, const void* q) {
    wr<uint32_t>(self, 0x00, 0x0065E8C4u);
    wr<uint32_t>(self, 0x04, rd<uint32_t>(p, 0x0));
    wr<uint32_t>(self, 0x08, rd<uint32_t>(p, 0x4));
    wr<uint32_t>(self, 0x0C, rd<uint32_t>(p, 0x8));
    wr<uint32_t>(self, 0x10, rd<uint32_t>(q, 0x0));
    wr<uint32_t>(self, 0x14, rd<uint32_t>(q, 0x4));
    wr<uint32_t>(self, 0x18, rd<uint32_t>(q, 0x8));
    return self;
}

} // namespace h2::impl
