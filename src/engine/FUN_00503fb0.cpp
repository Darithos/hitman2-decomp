// FUN_00503fb0 -- 0x00503FB0 -- store one dword argument into this+0xF5 (an UNALIGNED field) and return it. Called once, from 0x00571BD3 (`fstp [esp]` of a float, then `call`:
// the argument is a float passed on the stack, stored as its raw 4 bytes).
//
//   uint32_t __thiscall FUN_00503fb0(void* this, uint32_t v);      // RET 4; EAX = v (`mov eax,[esp+4]`, all of EAX)
//
//   *(uint32_t*)(this + 0xF5) = v;          // raw dword copy, unaligned
//   return v;
//
// Verified in the function lab (tests/lab/FUN_00503fb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00503fb0(void* self, void* /*edx*/, uint32_t v) {
    h2::wr<uint32_t>(self, 0xF5, v);
    return v;
}

} // namespace h2::impl
