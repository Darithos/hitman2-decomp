// ZENVIRONMENT constructor -- 0x0043A0A0 -- run the base (ZLIGHT) constructor 0x00442970 with the same three arguments, then set the ZENVIRONMENT vtable and fields.
//
//   ZENVIRONMENT* __thiscall ZENVIRONMENT_ctor(ZENVIRONMENT* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00442970(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00640E80                (vtable)
// this->0x18 = 0x3000
// this->0x1C = this
// this->0x20 = this
// The stores come AFTER the base constructor call (it writes the same dwords itself). Returns this.
// Verified in the function lab (tests/lab/ZENVIRONMENT_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZENVIRONMENT_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00442970, self, a1, a2, a3);
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x00, 0x00640E80u);
    wr<uint32_t>(self, 0x18, 0x3000u);
    wr<uint32_t>(self, 0x1C, me);
    wr<uint32_t>(self, 0x20, me);
    return self;
}

} // namespace h2::impl
