// FUN_005f9810 -- 0x005F9810 -- setter: this[3] = value (vtable slot, data xrefs 0x00661CAC, 0x00661E44, 0x006621CC; also called directly from 0x005F4339).
//
//   uint32_t __thiscall FUN_005f9810(void* this, uint32_t value);   // RET 4; EAX = value (`mov eax,[esp+4]`, all of EAX)
//
//   this[3] = value;  return value;          // [this + 0xC]
//
// Verified in the function lab (tests/lab/FUN_005f9810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9810(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0xC, value);
    return value;
}

} // namespace h2::impl
