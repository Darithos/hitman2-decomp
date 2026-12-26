// ZBloodSplatters vtable slot 5 -- 0x0044DE00 -- wrapper: calls 0x0044C0F0(this, arg) (= ZBoxPrimitive_vf133) and normalises AL to 0/1.
//
//   uint32_t __thiscall ZBloodSplatters_vf005(ZBloodSplatters* this, void* arg);   // RET 4; AL = (AL of the call != 0), bits 8..31 = bits 8..31 of the call's EAX (see below)
//
// r = 0x0044C0F0(this, arg)            (__thiscall, ECX = this passed straight through: the wrapper never touches ECX (so the .calls.txt "ecx=no" is not a __stdcall); one stack arg, RET 4)
// return (r & 0xFFFFFF00) | (AL(r) != 0)      -- `test al,al ; setnz al ; ret 4`: only AL is written, so bits 8..31 are those of the call's result
//
// EAX FACTS: only AL is defined by this function; bits 8..31 come from 0x0044C0F0, which itself ends in `setnz al` after 0x0043BBF0 and has no path that skips that call; 0x0043BBF0 ends
// `call 0x0042BDC0 ; mov al,1` and 0x0042BDC0 `mov eax,esi`, so no callee on the chain hands back the caller's EAX (the real result is (arg & 0xFFFFFF00) | 1). A plain call result is exact.
// It is a uint32_t, not a bool: callers see the upper bits.
// Verified in the function lab (tests/lab/ZBloodSplatters_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBloodSplatters_vf005(void* self, void* /*edx*/, void* arg) {
    const uint32_t r = h2::callThis<uint32_t>(0x0044C0F0, self, arg);
    return (r & 0xFFFFFF00u) | ((r & 0xFFu) != 0u ? 1u : 0u);
}

} // namespace h2::impl
