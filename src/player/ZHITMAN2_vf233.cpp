// ZHITMAN2 vtable slot 233 -- 0x0051F460 -- classify a 4-dword record (a1..a4): two known tags with an all-zero payload give 6 / 2, anything else goes to 0x00470530.
//
//   uint32_t __thiscall ZHITMAN2_vf233(ZHITMAN2* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);     // RET 16; EAX = 6, 2 or the result of 0x00470530
//
//   if (a1 == 0x00521900 && a2 == 0 && a3 == 0 && a4 == 0) return 6;       (the original also tests `a1 != 0` -- always true for this constant, the `je` is dead)
//   if (a1 == 0x00472230 && a2 == 0 && a3 == 0 && a4 == 0) return 2;       (same dead `a1 != 0` test)
//   return 0x00470530(a1, a2, a3, a4);                                      // the original builds the four dwords as a 16-byte by-value block on the stack
//                                                                            // (sub esp,0x10 ; [esp..]=a1,a2,a3,a4) and calls it: __stdcall, RET 0x10, `this` not used
// A tag mismatch on the first compare falls through to the second one; a non-zero payload with a matching tag also falls to the next step (6 is only for 0x00521900, 2 for 0x00472230).
// 0x00521900 / 0x00472230 are code addresses used as constants. EAX AT THE RET: the constants 6 / 2 (mov eax,imm) or the result of 0x00470530 (it writes EAX on every path, 0x470530 is
// not leaky: `mov eax,2` / `xor eax,eax` before its RET 0x10). The Ghidra body of this function stops at 0x0051F4B6; the real code continues to 0x0051F4D1 (the part driven here).
// Verified in the function lab (tests/lab/ZHITMAN2_vf233.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf233(void* /*self*/, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (a1 == 0x00521900u && a2 == 0u && a3 == 0u && a4 == 0u) return 6u;
    if (a1 == 0x00472230u && a2 == 0u && a3 == 0u && a4 == 0u) return 2u;
    return h2::callStd<uint32_t>(0x00470530, a1, a2, a3, a4);
}

} // namespace h2::impl
