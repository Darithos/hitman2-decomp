// FUN_00493DB0 -- 0x00493DB0 -- read two values from a byte stream (0x005C1430 twice) and store them at this+0x72 and this+0x76.
//
//   uint32_t __thiscall FUN_00493db0(void* this, void* stream);   // RET 4; EAX = the second 0x005C1430 result
//
//   this+0x72 = 0x005C1430(stream);      // __thiscall, ECX = stream, no stack argument, plain RET
//   this+0x76 = 0x005C1430(stream);      // the same call again (the callee advances the cursor behind the pointer it is given)
//   return the second result;            // `mov [esi+0x76],eax` leaves EAX alone, `pop esi ; ret 4`
//
// Referenced only from a vtable (data xref 0x0064C1A4), so the convention is the asm's: ECX = this (moved to ESI), one stack argument popped by RET 4.
// Callee-EAX (R1): 0x005C1430 (186 bytes, a type switch) leaves its value in EDX and ends every path with `mov eax,edx`, so it writes ALL of EAX on every path (read in the asm);
// a plain call is enough and the function's EAX does not depend on the caller's EAX. The fields at +0x72 / +0x76 are unaligned dwords (h2::wr).
// Verified in the function lab (tests/lab/FUN_00493db0.cpp), both calls mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00493db0(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint32_t>(self, 0x72, r1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint32_t>(self, 0x76, r2);
    return r2;
}

} // namespace h2::impl
