// FUN_005b1b00 -- 0x005B1B00 -- CCom base-class vtable store: this->[0] = 0x0063B380 (the destructor body of the 0x0065F270 view class and the Unwind funclets 0x00638040 / 0x00638060,
// which reach it by `mov ecx,[ebp-0x10] ; jmp 0x005B1B00`).
//
//   uint32_t __thiscall FUN_005b1b00(void* this);     // plain RET, no stack argument; EAX = the caller's EAX UNCHANGED (the function never writes EAX): `entryEax`
//
//   this->[0] = 0x0063B380 ;  return entryEax;
//
// The hook stub copies the caller's EAX into EDX for a function whose second parameter is `entryEax`. Verified in the function lab (tests/lab/FUN_005b1b00.cpp; EaxThunk).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b1b00(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0063B380u);
    return entryEax;
}

} // namespace h2::impl
