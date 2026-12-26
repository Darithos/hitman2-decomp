// ZGATE vtable slot 6 -- 0x0043A760 -- load the gate from a ZSaveGame stream: the ZGEOM base reader first, then the byte at +0x51 and the dword at +0x53.
//
//   uint32_t __thiscall ZGATE_vf006(ZGATE* this, ZSaveGame* stream);       // RET 4; EAX = see below (a "bool" that is NOT a clean 0/1)
//
// r = 0x0043BC30(this, stream)                       (__thiscall, RET 4: the ZGEOM slot-6 reader; ends with `mov al,1`)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX unchanged, `pop edi; pop esi; ret 4`; the real callee always returns AL = 1, so this path is
//                                                     only reachable with a different callee)
// 0x0042BE20(stream, this + 0x51)                    (__thiscall, RET 4: operator>>(bool*); reads 1 byte into this+0x51)
// r2 = 0x0042BDE0(stream, this + 0x53)               (__thiscall, RET 4: operator>>(int*); reads 4 bytes into the unaligned dword this+0x53)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1` rewrites ONLY AL: bits 8..31 stay what the last call left; 0x0042BDE0 ends in `mov eax,esi`, i.e. the stream
//                                                     pointer, so in the game EAX = (stream & 0xFFFFFF00) | 1; the result is NOT a clean bool and is declared uint32_t)
//
// Callee EAX audit: 0x0043BC30 writes the whole of EAX before its final `mov al,1` on every path (EAX is loaded from the stack / an object field first), 0x0042BE20 / 0x0042BDE0 end in
// `mov eax, esi`; none of them can return the caller's EAX, so plain calls are enough (no preload thunk).
// Verified in the function lab (tests/lab/ZGATE_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<uint8_t*>(self) + 0x51);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x53);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
