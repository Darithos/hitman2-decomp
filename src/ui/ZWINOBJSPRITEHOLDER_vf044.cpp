// ZWINOBJSPRITEHOLDER::vf044 -- 0x005AF550 -- vf5(), then run the cookie-driven enumeration (vf18 / vf20) to its end.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf044(ZWINOBJSPRITEHOLDER* this);                          // RET; RETURNS 0 (EAX = cookie[0], which is 0 when the loop ends; callers use it)
//
// this.vf5();  this.vf18(&cookie);  this.vf20(&cookie);  while (cookie[0]) this.vf20(&cookie);  return cookie[0];   // == 0
// (`cookie` is a 12-byte local of the original; slot 20 writes it and only its first dword is tested.)
// EAX AUDIT: the last instructions before the `ret` are `MOV EAX,[cookie]; TEST EAX,EAX; JZ/JNZ`, so on every path EAX is the (zero) first cookie dword. Verified in the function lab
// (tests/lab/ZWINOBJSPRITEHOLDER_vf044.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf044(void* self, void* /*edx*/) {
    uint32_t cookie[3];
    h2::vcall<void>(self, 5);
    h2::vcall<void>(self, 18, &cookie[0]);
    h2::vcall<void>(self, 20, &cookie[0]);
    while (cookie[0] != 0) h2::vcall<void>(self, 20, &cookie[0]);
    return cookie[0];                                           // 0
}

} // namespace h2::impl
