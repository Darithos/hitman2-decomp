// ZWINOBJ constructor -- 0x004B9320 -- run the base (ZSTDOBJ) constructor 0x00455100 with the same three arguments, then set the ZWINOBJ vtable and fields.
//
//   ZWINOBJ* __thiscall ZWINOBJ_ctor(ZWINOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00455100(this, a1, a2, a3)       (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// then, all AFTER the base constructor call (it writes the vtable and several fields itself):
//   dword 0x1C,0x30,0x34,0x38,0x40,0x44,0x48 = 0;  byte 0x95,0x96 = 0
//   dword 0x18 = 0xFFFFFFFF;  dword 0x20 = 0x11;  dword 0x24 = 0x80;  byte 0x94 = 0xFF
//   dword 0x00 = 0x0064F230 (vtable)
//   dword 0x28,0x2C = 0x3F800000 (1.0f);  dword 0x4C,0x50,0x54 = 0x7E967699
// Returns this.
// Verified in the function lab (tests/lab/ZWINOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint32_t>(self, 0x38, 0u);
    wr<uint32_t>(self, 0x40, 0u);
    wr<uint8_t>(self, 0x95, 0u);
    wr<uint8_t>(self, 0x96, 0u);
    wr<uint32_t>(self, 0x44, 0u);
    wr<uint32_t>(self, 0x48, 0u);
    wr<uint32_t>(self, 0x18, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x20, 0x11u);
    wr<uint32_t>(self, 0x24, 0x80u);
    wr<uint8_t>(self, 0x94, 0xFFu);
    wr<uint32_t>(self, 0x00, 0x0064F230u);
    wr<uint32_t>(self, 0x28, 0x3F800000u);
    wr<uint32_t>(self, 0x2C, 0x3F800000u);
    wr<uint32_t>(self, 0x4C, 0x7E967699u);
    wr<uint32_t>(self, 0x50, 0x7E967699u);
    wr<uint32_t>(self, 0x54, 0x7E967699u);
    return self;
}

} // namespace h2::impl
