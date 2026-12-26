// ZBoxPrimitive vtable slot 133 -- 0x0044C0F0 -- wrapper: calls 0x0043BBF0(this, arg) (a Z2DOBJ-level save/load of two fields through the stream `arg`) and normalises AL to 0/1.
//
//   uint32_t __thiscall ZBoxPrimitive_vf133(ZBoxPrimitive* this, void* arg);   // RET 4; AL = (AL of the call != 0), bits 8..31 = bits 8..31 of the call's EAX (see below)
//
// r = 0x0043BBF0(this, arg)            (__thiscall, ECX = this is passed straight through: the wrapper never touches ECX; one stack arg, RET 4)
// return (r & 0xFFFFFF00) | (AL(r) != 0)      -- `test al,al ; setnz al ; ret 4`: only AL is written, so bits 8..31 are those of the call's result
//
// EAX FACTS: the original ends in `setnz al`, so only AL is defined by the wrapper itself; bits 8..31 come from the callee. 0x0043BBF0 always writes them: its last two instructions are
// `call 0x0042BDC0` (which ends `mov eax,esi`, i.e. the stream pointer, on its only path) and `mov al,1`; there is no early exit, so the callee never hands back the caller's EAX and a plain
// call result is exact. (The result is therefore (arg & 0xFFFFFF00) | 1 in the real game; the lab scripts arbitrary EAX values from the mock.) It is a uint32_t, not a bool: callers (and
// ZBloodSplatters_vf005, which wraps this function) get the upper bits too.
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf133.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_vf133(void* self, void* /*edx*/, void* arg) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, arg);
    return (r & 0xFFFFFF00u) | ((r & 0xFFu) != 0u ? 1u : 0u);
}

} // namespace h2::impl
