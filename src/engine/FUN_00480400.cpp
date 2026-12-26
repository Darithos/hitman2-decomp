// FUN_00480400 -- 0x00480400 -- (vtable slot at 0x0064AE04, no direct caller) reset the embedded sub-object at this+4 and clear the dword at this+0x51.
//
//   uint32_t __thiscall FUN_00480400(void* this);     // plain RET, no stack argument; EAX = the result of 0x0046F9B0 (`xor eax,eax` inside it, so 0)
//
//   r = 0x0046F9B0(this + 4) ;         // __thiscall, no stack argument, plain RET (RET 0, reads ECX first)
//   [this+0x51] = 0 ;                  // an unaligned dword
//   return r ;                         // nothing writes EAX after the call
//
// Callee-EAX: 0x0046F9B0 has one path and writes EAX in full (`xor eax,eax` at 0x0046F9BE, never changed afterwards), so no preload thunk is needed even though the original
// never sets EAX itself; the result of the call is returned as the original does (the lab mock returns a random value, which must come back unchanged). ESI (this) is saved and
// restored by the original; the callee preserves it.
// Verified in the function lab (tests/lab/FUN_00480400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00480400(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x0046F9B0, static_cast<uint8_t*>(self) + 4);
    h2::wr<uint32_t>(self, 0x51, 0u);
    return r;
}

} // namespace h2::impl
