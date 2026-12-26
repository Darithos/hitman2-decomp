// FUN_005f9310 -- 0x005F9310 -- reset: free the block at this+8, null it, run 0x005F9550, then tail-call 0x005F9340 (which clears two fields and returns 0).
//
//   uint32_t __thiscall FUN_005f9310(void* this);                   // plain RET, no stack argument; EAX = the result of 0x005F9340 (= 0, `xor eax,eax`)
//
//   p = [this+8] ; if (p) 0x005F4400(p);               // operator_delete, __cdecl (`push eax ; call ; add esp,4`)
//   [this+8] = 0 ;
//   0x005F9550(this);                                  // __thiscall, no stack argument, plain RET; result dead
//   return 0x005F9340(this);                           // `jmp 0x005F9340`: a tail call (same RET 0), EAX = its result; it writes all of EAX
//
// Direct caller: FUN_005ee700 at 0x005EE762 (`lea ecx,[esi+0x3e] ; call 0x005f9310`).
// Verified in the function lab (tests/lab/FUN_005f9310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9310(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 8);
    if (p) h2::callCdecl<uint32_t>(0x005F4400, p);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::callThis<uint32_t>(0x005F9550, self);
    return h2::callThis<uint32_t>(0x005F9340, self);
}

} // namespace h2::impl
