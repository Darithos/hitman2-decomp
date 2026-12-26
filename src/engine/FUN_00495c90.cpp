// FUN_00495c90 -- 0x00495C90 -- load method (vtable slot at 0x0064C2F4, no direct caller): let the base loader 0x00493F70 read the stream; when it reports success (AL != 0) read the dword
// at this+0x7A from the stream as well.
//
//   uint32_t __thiscall FUN_00495c90(void* this, void* stream);   // RET 4; EAX = r1 (loader failed) or (r2 & 0xFFFFFF00) | 1 (see below)
//
//   r1 = 0x00493F70(this /*ECX*/, stream);                // __thiscall, one stack argument, RET 4; `test al,al ; jnz`
//   if (AL(r1) == 0) return r1;                           // the whole EAX of the callee is returned unchanged (the original returns straight after the test)
//   r2 = 0x0042BDE0(stream /*ECX*/, this + 0x7A);         // operator>>(dword*): __thiscall, one stack argument (the ADDRESS this+0x7A), RET 4
//   return (r2 & 0xFFFFFF00) | 1;                         // `mov al,1`: only AL is written, bits 8..31 are the callee's EAX
//
// Callee-EAX: 0x00493F70 sets `mov al,1` after 0x0042BDE0 (which ends `mov eax,esi`), so its EAX never depends on the entry EAX; 0x0042BDE0 writes all of EAX on its single path. A plain
// call is enough (no preload thunk).
// Verified in the function lab (tests/lab/FUN_00495c90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00495c90(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x00493F70, self, stream);
    if ((r1 & 0xFFu) == 0u) return r1;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x7A);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
