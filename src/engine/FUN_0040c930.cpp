// FUN_0040c930 -- 0x0040C930 -- set the vtable pointer of this to 0x0063B888 (the base-class destructor body: called from FUN_0040c910, FUN_0040c9f0 and an SEH unwind funclet
// at 0x0062A2C3 that reaches it with `mov ecx,[ebp-0x10]; jmp 0x0040C930`).
//
//   uint32_t __thiscall FUN_0040c930(void* this);        // RET (no stack arguments); EAX is NEVER written
//
//   this->0x00 = 0x0063B888;
//   return entryEax;                                      // the original returns the CALLER's EAX unchanged
//
// The reimplementation takes `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX) and returns it.
// Verified in the function lab (tests/lab/FUN_0040c930.cpp): the original is entered through lab::EaxThunk with a random EAX, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040c930(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0x0063B888u);
    return entryEax;
}

} // namespace h2::impl
