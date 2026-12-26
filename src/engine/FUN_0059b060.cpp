// FUN_0059b060 -- 0x0059B060 -- timeslicing.h: initialise an object: store its vtable and the default values of six record slots.
//
//   void* __thiscall FUN_0059b060(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,ecx`, never written again)
//
//   [this] = 0x0065E8C0 (vtable stored by this very function; no slot number is used here);
//   for the word/dword pairs at +0x51/+0x53, +0x57/+0x59, +0x5D/+0x5F, +0x63/+0x65, +0x69/+0x6B, +0x6F/+0x71, +0x75/+0x77, +0x7F/+0x81, +0x85/+0x87: word = 1, dword = 0;
//   [this+0x8B] = 0; [this+0x7B] = 0; word [this+0x91] = 0; [this+0x93] = 0; word [this+0x4F] = 0x4E20; byte [this+4] = 0.
//
// All fields are unaligned (packed class). Verified in the function lab (tests/lab/FUN_0059b060.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059b060(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x0065E8C0u);
    h2::wr<uint16_t>(self, 0x51, 1);
    h2::wr<uint32_t>(self, 0x53, 0);
    h2::wr<uint16_t>(self, 0x57, 1);
    h2::wr<uint32_t>(self, 0x59, 0);
    h2::wr<uint16_t>(self, 0x5D, 1);
    h2::wr<uint32_t>(self, 0x5F, 0);
    h2::wr<uint16_t>(self, 0x63, 1);
    h2::wr<uint32_t>(self, 0x65, 0);
    h2::wr<uint16_t>(self, 0x69, 1);
    h2::wr<uint32_t>(self, 0x6B, 0);
    h2::wr<uint16_t>(self, 0x6F, 1);
    h2::wr<uint32_t>(self, 0x71, 0);
    h2::wr<uint16_t>(self, 0x75, 1);
    h2::wr<uint32_t>(self, 0x77, 0);
    h2::wr<uint16_t>(self, 0x7F, 1);
    h2::wr<uint32_t>(self, 0x81, 0);
    h2::wr<uint16_t>(self, 0x85, 1);
    h2::wr<uint32_t>(self, 0x87, 0);
    h2::wr<uint32_t>(self, 0x8B, 0);
    h2::wr<uint32_t>(self, 0x7B, 0);
    h2::wr<uint16_t>(self, 0x91, 0);
    h2::wr<uint32_t>(self, 0x93, 0);
    h2::wr<uint16_t>(self, 0x4F, 0x4E20);
    h2::wr<uint8_t>(self, 0x04, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
