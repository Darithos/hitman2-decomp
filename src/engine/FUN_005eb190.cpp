// FUN_005eb190 -- 0x005EB190 -- SDL engine vtable slot (data reference 0x006614A8): skip 0x14 bytes of a stream and run the loader 0x005EDFB0 on it; returns AL = 1.
//
//   uint32_t __thiscall FUN_005eb190(void* this, void* stream);     // RET 4; vtable data reference only (no direct caller)
//
//   stream->vf3(0x14) ;                    // `mov eax,[esi] ; ... call [eax+0xC]` with ONE stack argument (0x14), RET 4 (inferred from the stack balance: the stream class is any), result dead
//   r = 0x005EDFB0(this, stream) ;         // __thiscall RET 4 (194 bytes): its first instruction block writes EAX (`mov eax,[ebx]`) before any return, so the entry EAX plays no role
//   return (r & 0xFFFFFF00) | 1 ;          // `mov al,1`: ONLY AL is written, bits 8..31 = the callee's EAX (callee-EAX rule: the virtual call's EAX does not reach it)
// Verified in the function lab (tests/lab/FUN_005eb190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eb190(void* self, void* /*edx*/, void* stream) {
    h2::vcall<uint32_t>(stream, 3, 0x14u);
    const uint32_t r = h2::callThis<uint32_t>(0x005EDFB0, self, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
