// ZLightOverlay vtable slot 6 -- 0x0047AF60 -- load the light overlay from a ZLoadGame stream: the ZGEOM base reader, then the overlay's own rebuild routine 0x0047AF80.
//
//   uint32_t __thiscall ZLightOverlay_vf006(ZLightOverlay* this, ZLoadGame* stream);       // RET 4; EAX = (r & 0xFFFFFF00) | 1 (a "bool" that is NOT a clean 0/1), see below
//
// 0x0043BC30(this, stream)               (__thiscall, RET 4: the ZGEOM slot-6 reader; result ignored)
// r = 0x0047AF80(this)                   (__thiscall, no stack args, plain RET: builds six sub-objects (loop of 6 calls of 0x0047B030) and stores their pointers at this+0x70..)
// return (r & 0xFFFFFF00) | 1            (`mov al,1` rewrites ONLY AL: bits 8..31 stay what 0x0047AF80 left)
//
// EAX AT THE RET: 0x0047AF80 returns the result of its last 0x0047B030 call (`mov [esi],eax` ... `dec ebp ; jnz` ... `ret`; the loop runs six times, so it cannot return the caller's
// EAX unchanged) and every path of 0x0047B030 writes the whole of EAX (`xor eax,eax` or `mov eax,esi`): a plain call is enough, no preload thunk.
// The 0x0043BC30 result is overwritten by the 0x0047AF80 call.
// Verified in the function lab (tests/lab/ZLightOverlay_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLightOverlay_vf006(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0043BC30, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x0047AF80, self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
