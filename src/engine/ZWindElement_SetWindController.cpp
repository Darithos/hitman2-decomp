// ZWindElement_SetWindController -- 0x004B1390 -- vtable method (data ref 0x0064E8E4): store the two arguments at this+0x72 and this+0x76.
//
//   uint32_t __thiscall ZWindElement_SetWindController(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = a (`mov eax,[esp+4]`, never overwritten)
//
//   [this+0x72] = a;  [this+0x76] = b;  return a;
//
// R1: `mov eax,[esp+4]` writes all of EAX and nothing touches it afterwards: the first argument is the result (a plain `uint32_t`).
// Convention read from the asm (ECX = this, two stack arguments, RET 8); only a vtable reference exists.
// Verified in the function lab (tests/lab/ZWindElement_SetWindController.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZWindElement_SetWindController(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::wr<uint32_t>(self, 0x72, a);
    h2::wr<uint32_t>(self, 0x76, b);
    return a;
}

} // namespace h2::impl
