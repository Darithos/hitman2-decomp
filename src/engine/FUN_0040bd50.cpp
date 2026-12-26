// FUN_0040bd50 -- 0x0040BD50 -- store a byte into a global byte table: table[index] = DL, table at 0x0068344C (called 5 times from FUN_00413230 with index 0..4 in ECX).
//
//   void __fastcall FUN_0040bd50(uint32_t index /*ECX*/, uint32_t value /*EDX, only DL is used*/);      // RET, no stack arguments: both arguments are registers
//
//   *(uint8_t*)(0x0068344C + index) = (uint8_t)EDX;          // `mov byte ptr [ecx + 0x68344C], dl`: ECX is used as a full 32-bit index
//
// EAX AT THE RET: never written, so the original hands back the CALLER's EAX. A reimplementation cannot take entryEax here (EDX is an input), so it returns nothing. The callers
// (FUN_00413230: `fld [esi+..]; call 0x005A145C; mov dl,al; xor ecx,ecx; call 0x0040BD50`, then the next fld / call) overwrite EAX before reading it.
// Global written: the byte table at 0x0068344C (the test declares 16 bytes and drives index 0..15). Verified in the function lab (tests/lab/FUN_0040bd50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void __fastcall FUN_0040bd50(uint32_t index, uint32_t value) {
    h2::gset<uint8_t>(0x0068344C + index, static_cast<uint8_t>(value));
}

} // namespace h2::impl
