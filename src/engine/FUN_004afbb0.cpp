// FUN_004afbb0 -- 0x004AFBB0 -- read two values from a property stream into this+0x76 and this+0x7A and clear this+0x72 (vtable slot only: 0x0064E628).
//
//   uint32_t __thiscall FUN_004afbb0(void* this, uint32_t unused, void* stream);          // RET 8; EAX = the result of the SECOND 0x005C1430 call (all of EAX)
//
// The first stack argument is never read (`mov edi,[esp+0x10]` is the second one, the stream): both reads go through 0x005C1430 with ECX = stream.
//
//   this->0x76 = 0x005C1430(stream);        // __thiscall, no stack argument, plain RET; reads one variant record from the stream (int result in EAX)
//   this->0x7A = 0x005C1430(stream);
//   this->0x72 = 0;
//   return <result of the second call>;     // `mov [esi+0x7a],eax ; mov [esi+0x72],0` leave EAX alone
//
// Callee-EAX: 0x005C1430 writes EAX on every one of its exits (`mov eax,edx`; the string path falls into the same epilogue), so a plain call is exact and the function does not depend on
// the caller's entry EAX (no entryEax). Verified in the function lab (tests/lab/FUN_004afbb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004afbb0(void* self, void* /*edx*/, uint32_t /*unused*/, void* stream) {
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1430, stream));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint32_t>(self, 0x7A, r);
    h2::wr<uint32_t>(self, 0x72, 0u);
    return r;
}

} // namespace h2::impl
