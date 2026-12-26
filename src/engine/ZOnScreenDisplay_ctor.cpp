// ZOnScreenDisplay constructor -- 0x00561860 -- run the base (ZSTDOBJ) constructor 0x00455100 with the same three arguments, then set the ZOnScreenDisplay vtable and initialise the fields.
//
//   ZOnScreenDisplay* __thiscall ZOnScreenDisplay_ctor(ZOnScreenDisplay* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS: `mov eax,esi` before the RET)
//
// 0x00455100(this, a1, a2, a3)        (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// then, in the original's order (every store comes AFTER the base constructor call):
//   this->0x000 (dword) = 0x0065D340  (vtable of ZOnScreenDisplay)
//   this->0x611 (dword) = 0xFFFFFFFF
//   this->0x671 (dword) = 0x64
//   bytes = 1:  this->0x602, 0x604, 0x603, 0x605
//   bytes = 0:  this->0x607, 0x60C, 0x60D, 0x60E, 0x60F
//   dwords = 0: this->0x615, 0x619, 0x63D, 0x639, 0x635, 0x649, 0x645, 0x641, 0x655, 0x651, 0x64D, 0x695, 0x691, 0x68D, 0x6A1, 0x69D, 0x699, 0x6B5, 0x6B1, 0x6AD
// (all the dword fields sit at odd offsets: unaligned stores.)  Returns this.
// Verified in the function lab (tests/lab/ZOnScreenDisplay_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZOnScreenDisplay_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x000, 0x0065D340u);
    wr<uint32_t>(self, 0x611, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x671, 0x64u);
    wr<uint8_t>(self, 0x602, 1);
    wr<uint8_t>(self, 0x604, 1);
    wr<uint8_t>(self, 0x603, 1);
    wr<uint8_t>(self, 0x605, 1);
    wr<uint8_t>(self, 0x607, 0);
    wr<uint8_t>(self, 0x60C, 0);
    wr<uint8_t>(self, 0x60D, 0);
    wr<uint8_t>(self, 0x60E, 0);
    wr<uint8_t>(self, 0x60F, 0);
    wr<uint32_t>(self, 0x615, 0u);
    wr<uint32_t>(self, 0x619, 0u);
    wr<uint32_t>(self, 0x63D, 0u);
    wr<uint32_t>(self, 0x639, 0u);
    wr<uint32_t>(self, 0x635, 0u);
    wr<uint32_t>(self, 0x649, 0u);
    wr<uint32_t>(self, 0x645, 0u);
    wr<uint32_t>(self, 0x641, 0u);
    wr<uint32_t>(self, 0x655, 0u);
    wr<uint32_t>(self, 0x651, 0u);
    wr<uint32_t>(self, 0x64D, 0u);
    wr<uint32_t>(self, 0x695, 0u);
    wr<uint32_t>(self, 0x691, 0u);
    wr<uint32_t>(self, 0x68D, 0u);
    wr<uint32_t>(self, 0x6A1, 0u);
    wr<uint32_t>(self, 0x69D, 0u);
    wr<uint32_t>(self, 0x699, 0u);
    wr<uint32_t>(self, 0x6B5, 0u);
    wr<uint32_t>(self, 0x6B1, 0u);
    wr<uint32_t>(self, 0x6AD, 0u);
    return self;
}

} // namespace h2::impl
