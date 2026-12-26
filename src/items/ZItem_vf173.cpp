// ZItem vtable slot 173 -- 0x00474340 -- exchange: store a new dword at +0x68, return the previous one.
// 
//   uint32_t __thiscall ZItem_vf173(ZItem* this, uint32_t newValue);        // RET 4
//
// Verified in the function lab (tests/lab/ZItem_vf173.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf173(void* self, void* /*edx*/, uint32_t newValue) {
    const uint32_t old = rd<uint32_t>(self, 0x68);
    wr<uint32_t>(self, 0x68, newValue);
    return old;
}

} // namespace h2::impl
