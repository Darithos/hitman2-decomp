// ZEngineDataBase_SetPackTime -- 0x00401640 -- store the low byte of the stack argument into the byte at this+0xBAE.
//
//   uint32_t __thiscall ZEngineDataBase_SetPackTime(ZEngineDataBase* this, uint32_t value);   // RET 4; only AL = (uint8_t)value is written (mov al,[esp+4])
//
// EAX bits 8..31 are the CALLER's EAX on entry (`entryEax`), AL = low byte of the argument.
// Verified in the function lab (tests/lab/ZEngineDataBase_SetPackTime.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_SetPackTime(void* self, uint32_t entryEax, uint32_t a0) {
    const uint8_t b = (uint8_t)a0;
    h2::wr<uint8_t>(self, 0xBAE, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
