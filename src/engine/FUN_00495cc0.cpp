// FUN_00495cc0 -- 0x00495CC0 -- save method (vtable slot at 0x0064C2F0, no direct caller): let the base saver 0x004FF520 write the stream; when it reports success (AL != 0) write the dword
// at this+0x7A into the stream as well.
//
//   uint32_t __thiscall FUN_00495cc0(void* this, void* stream);   // RET 4; EAX = r1 (saver failed) or (r2 & 0xFFFFFF00) | 1 (see below)
//
//   r1 = 0x004FF520(this /*ECX*/, stream);                // __thiscall, one stack argument, RET 4; `test al,al ; jnz`
//   if (AL(r1) == 0) return r1;                           // the whole EAX of the callee is returned unchanged (the original returns straight after the test)
//   v = [this + 0x7A];                                    // read AFTER the first call (`push ecx ; mov ecx,[esi+0x7a] ; mov eax,esp ; mov [eax],ecx`: the pushed slot IS the argument)
//   r2 = 0x0042BDC0(stream /*ECX*/, v);                   // operator<<(dword): __thiscall, one stack argument (the VALUE), RET 4
//   return (r2 & 0xFFFFFF00) | 1;                         // `mov al,1`: only AL is written, bits 8..31 are the callee's EAX
//
// Callee-EAX: 0x004FF520 ends `mov al,1` after 0x0042BDC0 (which ends `mov eax,esi`), so its EAX never depends on the entry EAX; 0x0042BDC0 writes all of EAX on its single path. A plain
// call is enough (no preload thunk).
// Verified in the function lab (tests/lab/FUN_00495cc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00495cc0(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x004FF520, self, stream);
    if ((r1 & 0xFFu) == 0u) return r1;
    const uint32_t v = h2::rd<uint32_t>(self, 0x7A);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
