// FUN_005f97c0 -- 0x005F97C0 -- setter: this[1] = value (vtable slot, data xrefs 0x00661C94, 0x00661E2C, 0x00661F2C, 0x006621A4, 0x006621B4; no direct caller).
//
//   uint32_t __thiscall FUN_005f97c0(void* this, uint32_t value);   // RET 4; EAX = value (`mov eax,[esp+4]`, all of EAX)
//
//   this[1] = value;  return value;
//
// Verified in the function lab (tests/lab/FUN_005f97c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f97c0(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 4, value);
    return value;
}

} // namespace h2::impl
