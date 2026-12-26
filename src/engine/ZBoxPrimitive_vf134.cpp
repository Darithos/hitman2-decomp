// ZBoxPrimitive vtable slot 134 -- 0x0044C110 -- run virtual slot 128, then the ZGEOM stream reader 0x0043BC30(stream), and report "reader returned non-zero in AL".
//
//   uint32_t __thiscall ZBoxPrimitive_vf134(ZBoxPrimitive* this, void* stream);     // RET 4; EAX = (reader EAX & 0xFFFFFF00) | (AL != 0)
//
// this.vf128()                           (call [vtable + 0x200], __thiscall, no stack args; its result is overwritten by the next call, so it is ignored)
// r = 0x0043BC30(this, stream)           (__thiscall, 1 stack arg, ZGEOM_vf006)
// test al, al ; setnz al                 -> only AL is rewritten: the UPPER 24 BITS OF EAX are the reader's (NOT zero), AL = (r.AL != 0)
// return (r & 0xFFFFFF00) | (AL(r) != 0 ? 1 : 0)
//
// EAX AT THE RET: 0x0043BC30 writes the whole EAX on every path (`mov eax,[esp+0xc]` before its first branch, ends `mov al,1`), so the upper bits do not depend on the
// caller's EAX and a plain call is enough. In the game the reader's AL is always 1, i.e. EAX = 1 or ([reader's this+0x10] & 0xFFFFFF00) | 1.
// The upper bits are returned as the callee left them (the type is uint32_t, not bool: a bool would lose them).
// The slot-128 target of ZBoxPrimitive (0x004552B0, which tail-calls 0x005BBB50) is called exactly once, BEFORE the reader and with the vtable read before it.
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf134.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_vf134(void* self, void* /*edx*/, void* stream) {
    h2::vcall<void>(self, 128);
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    return (r & 0xFFFFFF00u) | (((r & 0xFFu) != 0u) ? 1u : 0u);
}

} // namespace h2::impl
