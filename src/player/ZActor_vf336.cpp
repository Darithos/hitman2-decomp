// ZActor vtable slot 336 -- 0x004654E0 -- exchange: store a new dword at +0x574, return the previous one.
//
//   uint32_t __thiscall ZActor_vf336(ZActor* this, uint32_t newValue);       // RET 4
//
// Verified in the function lab (tests/lab/ZActor_vf336.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf336(void* self, void* /*edx*/, uint32_t newValue) {
    const uint32_t old = rd<uint32_t>(self, 0x574);
    wr<uint32_t>(self, 0x574, newValue);
    return old;
}

} // namespace h2::impl
