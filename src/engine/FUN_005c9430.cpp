// FUN_005c9430 -- 0x005C9430 -- base-class destructor body: set the vtable pointer at this+0 to 0x0065F680 (called by FUN_005c93f0 at 0x005C93F3 only).
//
//   uint32_t __thiscall FUN_005c9430(void* this);             // plain RET, no stack argument; EAX = the CALLER's EAX unchanged (the function never writes EAX): `entryEax`
//
//   [this] = 0x0065F680 ; ret
//
// EDX is not read, so the hook stub's copy of the caller's EAX in EDX (`uint32_t entryEax`) is used and returned unchanged (the only caller ignores EAX, but any caller would see it unchanged).
// Verified in the function lab (tests/lab/FUN_005c9430.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9430(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065F680u);
    return entryEax;
}

} // namespace h2::impl
