// FUN_005990e0 -- 0x005990E0 -- thin wrapper (zpathfinder3.cpp): call 0x00598FB0 with the argument and the constant 1 (a stream-style "read" mode), ECX passed through.
//
//   uint32_t __thiscall FUN_005990e0(void* this, uint32_t a1);       // RET 4; EAX = the callee's EAX
//
//   return 0x00598FB0(this, a1, 1);                                  // thiscall, RET 8; pushed 1 then a1, so a1 is the first stack argument
//
// ECX is not touched by the wrapper (it reaches the callee as `this`). Callee-EAX: 0x00598FB0 ends `xor eax,eax ; ... ret 8` on its early path and `mov eax,ebp ; sub eax,ecx ; ... ret 8`
// on the other: EAX is written in full on every path, so a plain call is exact (no preload thunk needed). Decided from 0x00598FB0's asm (its only two RETs, 0x00599020 and 0x005990DC).
// Verified in the function lab (tests/lab/FUN_005990e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005990e0(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00598FB0, self, a1, 1u);
}

} // namespace h2::impl
