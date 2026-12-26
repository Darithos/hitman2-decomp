// FUN_005b9940 -- 0x005B9940 -- (iozip.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0041B303 of the verified thunk FUN_0041b300) set the flag byte
// this+0x217 from the sign of the argument and return the previous flag as 0 / -1.
//
//   uint32_t __thiscall FUN_005b9940(void* this, int32_t v);     // RET 4
//
//   eax = [this+0x217] (byte) ? 0xFFFFFFFF : 0;                  // `xor eax,eax ; test dl,dl ; je ; or eax,-1`
//   [this+0x217] = 0; if (v < 0) [this+0x217] = 1;               // the original stores 0 first, then 1 for a negative argument (same final byte)
//
// EAX is written in full on every path (0 or -1).
// Verified in the function lab (tests/lab/FUN_005b9940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9940(void* self, void* /*edx*/, int32_t v) {
    const uint32_t old = (h2::rd<uint8_t>(self, 0x217) != 0) ? 0xFFFFFFFFu : 0u;
    h2::wr<uint8_t>(self, 0x217, static_cast<uint8_t>(v < 0 ? 1 : 0));
    return old;
}

} // namespace h2::impl
