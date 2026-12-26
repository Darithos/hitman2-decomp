// FUN_005b2010 -- 0x005B2010 -- CCom-family slot 3 of the 0x0065F270 view class (data reference only, 0x0065F27C): clear the dword at this+0xC.
//
//   uint32_t __thiscall FUN_005b2010(void* this);     // plain RET, no stack argument; EAX = the caller's EAX UNCHANGED (the function never writes EAX): `entryEax`
//
//   this->[0x0C] = 0 ;  return entryEax;
//
// The hook stub copies the caller's EAX into EDX for a function whose second parameter is `entryEax`. Verified in the function lab (tests/lab/FUN_005b2010.cpp; EaxThunk).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b2010(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x0C, 0u);
    return entryEax;
}

} // namespace h2::impl
