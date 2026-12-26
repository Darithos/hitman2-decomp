// FUN_0040be90 -- 0x0040BE90 -- store ECX, EDX and one stack argument into three globals (called once, from FUN_00411990 at 0x00411A88, with ECX = -1, EDX = 1, push 1).
//
//   uint32_t __fastcall FUN_0040be90(uint32_t a /*ECX*/, uint32_t b /*EDX*/, uint32_t c);      // RET 4: ECX, EDX and ONE stack argument
//
//   [0x006A5A9C] = a (ECX);  [0x006A5AA0] = b (EDX);  [0x006A5AA4] = c;       // raw dword copies, in this order
//   return c;                                                                   // `mov eax,[esp+4]` stays in EAX: callers may read it
//
// Globals written (declared in the lab test): 0x006A5A9C, 0x006A5AA0, 0x006A5AA4. Verified in the function lab (tests/lab/FUN_0040be90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040be90(uint32_t a, uint32_t b, uint32_t c) {
    h2::gset<uint32_t>(0x006A5A9C, a);
    h2::gset<uint32_t>(0x006A5AA0, b);
    h2::gset<uint32_t>(0x006A5AA4, c);
    return c;
}

} // namespace h2::impl
