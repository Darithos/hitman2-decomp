// CStressMeter_Init -- 0x0055FA80 -- thin wrapper (stressmeter.cpp; referenced only from a vtable slot, 0x0065D200): forward the SECOND stack argument to 0x0055FA90.
//
//   uint32_t __thiscall CStressMeter_Init(void* this, uint32_t a0 /*unused*/, uint32_t a1);   // RET 8; EAX = the result of 0x0055FA90 (all of EAX)
//
//   mov eax,[esp+8] ; push eax ; call 0x0055FA90 ; ret 8      // ECX (this) is untouched and goes straight into the callee
//
// 0x0055FA90 is __thiscall with one stack argument (RET 4, reads ECX first, its deepest stack read is the argument). It writes EAX at its very first instruction
// (`mov eax,[0x006A8C64]`) and ends every path with a call result or that load, so the result is a full EAX and no entry-EAX preload is needed (callee-EAX rule: read in its asm).
// The first stack argument is never read. No direct caller (vtable slot only): the convention comes from the asm (`RET 8`, ECX goes into the callee unchanged).
// Verified in the function lab (tests/lab/CStressMeter_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CStressMeter_Init(void* self, void* /*edx*/, uint32_t /*a0*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x0055FA90, self, a1);
}

} // namespace h2::impl
