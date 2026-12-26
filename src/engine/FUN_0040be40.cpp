// FUN_0040be40 -- 0x0040BE40 -- store ECX and EDX into two globals (called once, from FUN_00411990 at 0x00411A70, with `xor edx,edx; mov ecx,edi`).
//
//   void __fastcall FUN_0040be40(uint32_t a /*ECX*/, uint32_t b /*EDX*/);      // RET, no stack arguments: BOTH arguments are registers
//
//   [0x006A5A5C] = ECX;   [0x006A58E0] = EDX;        // in this order, raw dword copies
//
// EAX AT THE RET: never written, so the original hands back the CALLER's EAX. A reimplementation cannot take entryEax here (the hook stub passes the entry EAX in EDX, and EDX is
// an INPUT of this function), so it returns nothing. The only caller (FUN_00411990 0x00411A70) does not read EAX after the call (`xor edx,edx; mov ecx,edi; call 0x0040BD40`),
// and the lab does not compare EAX for this function (void).
// Globals written: 0x006A5A5C, 0x006A58E0 (declared in the lab test). Verified in the function lab (tests/lab/FUN_0040be40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void __fastcall FUN_0040be40(uint32_t a, uint32_t b) {
    h2::gset<uint32_t>(0x006A5A5C, a);
    h2::gset<uint32_t>(0x006A58E0, b);
}

} // namespace h2::impl
