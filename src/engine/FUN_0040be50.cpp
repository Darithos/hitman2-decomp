// FUN_0040be50 -- 0x0040BE50 -- store six values into six globals (called once, from FUN_00411990 at 0x00411AA4).
//
//   uint32_t __fastcall FUN_0040be50(uint32_t a /*ECX*/, uint32_t b /*EDX*/, uint32_t c, uint32_t d, uint32_t e, uint32_t f);    // RET 0x10: ECX, EDX and FOUR stack arguments
//
//   [0x006A5A90] = a (ECX);  [0x00683458] = b (EDX);  [0x006A5A94] = c;  [0x0068345C] = d;  [0x006A5A98] = e;  [0x00683460] = f;     // raw dword copies, in this order
//   return f;                                                          // the last `mov eax,[esp+0x10]` stays in EAX: callers may read it
//
// The caller pushes (7D0h, 0, ECX-of-the-engine-block+0x68, 0) and has ECX = 0, EDX = [sys+0x64]: a = 0, b = [sys+0x64], c = 0, d = [sys+0x68], e = 0, f = 0x7D0.
// Globals written (declared in the lab test): 0x006A5A90, 0x00683458, 0x006A5A94, 0x0068345C, 0x006A5A98, 0x00683460.
// Verified in the function lab (tests/lab/FUN_0040be50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040be50(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    h2::gset<uint32_t>(0x006A5A90, a);
    h2::gset<uint32_t>(0x00683458, b);
    h2::gset<uint32_t>(0x006A5A94, c);
    h2::gset<uint32_t>(0x0068345C, d);
    h2::gset<uint32_t>(0x006A5A98, e);
    h2::gset<uint32_t>(0x00683460, f);
    return f;
}

} // namespace h2::impl
