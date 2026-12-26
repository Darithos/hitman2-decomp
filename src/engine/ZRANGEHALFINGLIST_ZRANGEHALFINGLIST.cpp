// ZRANGEHALFINGLIST_ZRANGEHALFINGLIST -- 0x004A0C50 -- constructor of ZRANGEHALFINGLIST: store the three arguments and clear four fields. Returns this.
//
//   void* __thiscall ZRANGEHALFINGLIST_ZRANGEHALFINGLIST(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (`mov eax,ecx`, all of EAX)
//
//   this->0x10 = a1;  this->0x04 = a3;  this->0x00 = a2;                       // `mov ecx,[esp+4] ; mov [eax+0x10],ecx` ... the stores are in this order
//   this->0x08 = 0;   this->0x14 = 0;   this->0x18 = 0;   this->0x0C = 0;      // `xor ecx,ecx` then four stores
//   return this;
//
// Callers: two direct calls in InitHalfingLists (0x004A009F and 0x004A00F2: `push size ; push counter ; push owner ; mov ecx,<new object> ; call`, then EAX is stored in a table), so
// the convention is __thiscall (ECX = this, three stack arguments, RET 12) and EAX = this is read. Plain stores, no calls, no globals.
// Verified in the function lab (tests/lab/ZRANGEHALFINGLIST_ZRANGEHALFINGLIST.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

void* __fastcall ZRANGEHALFINGLIST_ZRANGEHALFINGLIST(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    wr<uint32_t>(self, 0x10, a1);
    wr<uint32_t>(self, 0x04, a3);
    wr<uint32_t>(self, 0x00, a2);
    wr<uint32_t>(self, 0x08, 0u);
    wr<uint32_t>(self, 0x14, 0u);
    wr<uint32_t>(self, 0x18, 0u);
    wr<uint32_t>(self, 0x0C, 0u);
    return self;
}

} // namespace h2::impl
