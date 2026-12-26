// ZCONTROL constructor -- 0x004BEF40 -- run the base (ZWINGROUP) constructor 0x004B9010 with the same three arguments, then clear the ZCONTROL fields,
// set the ZCONTROL vtable and the default colours.
//
//   ZCONTROL* __thiscall ZCONTROL_ctor(ZCONTROL* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (ALWAYS)
//
// 0x004B9010(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x60 = this->0x64 = this->0x68 = this->0x6C = this->0x70 = this->0x74 = 0        (dwords)
// this->0x8B = 0                         (byte)
// this->0x00 = 0x00650350                (vtable)
// this->0x88 = 1                         (byte)
// this->0x8C = 0xFF990000   this->0x90 = 0xFFFF0000   this->0x94 = 0xFF009900
// this->0x98 = 0xFF00FF00   this->0x9C = 0xFF666666   this->0xA0 = 0xFF66FF66
// All stores come AFTER the base constructor call (it writes the vtable and its own fields). The stores never overlap each other, so their order is not
// observable. Returns this (`mov eax, esi` just before the RET).
// Verified in the function lab (tests/lab/ZCONTROL_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9010, self, a1, a2, a3);
    wr<uint32_t>(self, 0x68, 0u);
    wr<uint8_t>(self, 0x8B, 0u);
    wr<uint32_t>(self, 0x70, 0u);
    wr<uint32_t>(self, 0x74, 0u);
    wr<uint32_t>(self, 0x6C, 0u);
    wr<uint32_t>(self, 0x60, 0u);
    wr<uint32_t>(self, 0x64, 0u);
    wr<uint32_t>(self, 0x00, 0x00650350u);
    wr<uint8_t>(self, 0x88, 1u);
    wr<uint32_t>(self, 0x8C, 0xFF990000u);
    wr<uint32_t>(self, 0x90, 0xFFFF0000u);
    wr<uint32_t>(self, 0x94, 0xFF009900u);
    wr<uint32_t>(self, 0x98, 0xFF00FF00u);
    wr<uint32_t>(self, 0x9C, 0xFF666666u);
    wr<uint32_t>(self, 0xA0, 0xFF66FF66u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
