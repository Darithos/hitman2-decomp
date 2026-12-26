// ZScrollArea constructor -- 0x004C18C0 -- run the base (ZCONTROL) constructor 0x004BEF40 with the same three arguments, then clear six fields, set the ZScrollArea vtable and +0xAC = 3000.
//
//   ZScrollArea* __thiscall ZScrollArea_ctor(ZScrollArea* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x004BEF40(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored: the original
//                                         overwrites EAX with `xor eax,eax` right after the call and ends with `mov eax,esi`)
// this->0xA8 = 0; this->0xA4 = 0; this->0xB8 = 0; this->0xB0 = 0; this->0xB4 = 0;   (dwords)
// this->0xBC = 0                                                                    (ONE byte: `mov [esi+0xBC],al` with al = 0; the three bytes after it are not touched)
// this->0x00 = 0x00651640                                                           (vtable of ZScrollArea)
// this->0xAC = 0x00000BB8                                                           (3000)
// All stores come AFTER the base constructor call and in this order. Returns this (`mov eax, esi`, a full 32-bit pointer).
// Verified in the function lab (tests/lab/ZScrollArea_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZScrollArea_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BEF40, self, a1, a2, a3);
    wr<uint32_t>(self, 0xA8, 0u);
    wr<uint32_t>(self, 0xA4, 0u);
    wr<uint32_t>(self, 0xB8, 0u);
    wr<uint32_t>(self, 0xB0, 0u);
    wr<uint32_t>(self, 0xB4, 0u);
    wr<uint8_t>(self, 0xBC, 0u);
    wr<uint32_t>(self, 0x00, 0x00651640u);
    wr<uint32_t>(self, 0xAC, 0x00000BB8u);
    return self;
}

} // namespace h2::impl
