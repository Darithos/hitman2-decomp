// ZGATE vtable slot 5 -- 0x0043A720 -- save the gate to a ZSaveGame stream: the ZGEOM base writer first, then the byte at +0x51 and the dword at +0x53.
//
//   uint32_t __thiscall ZGATE_vf005(ZGATE* this, ZSaveGame* stream);       // RET 4; EAX = see below (a "bool" that is NOT a clean 0/1)
//
// r = 0x0043BBF0(this, stream)                       (__thiscall, RET 4: the ZGEOM slot-5 writer; ends with `mov al,1`)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX unchanged, `pop edi; pop esi; ret 4`; the real callee always returns AL = 1, so this path is
//                                                     only reachable with a different callee)
// 0x0042BE00(stream, (uint32_t)byte [this+0x51])     (__thiscall, RET 4: operator<<(bool); the byte is zero-extended into the pushed dword, read AFTER the first call)
// r2 = 0x0042BDC0(stream, dword [this+0x53])         (__thiscall, RET 4: operator<<(int); unaligned dword read AFTER the previous call, so a callee that changes the object is seen)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1` rewrites ONLY AL: bits 8..31 stay what the last call left; 0x0042BDC0 ends in `mov eax,esi`, i.e. the stream
//                                                     pointer, so in the game EAX = (stream & 0xFFFFFF00) | 1; the result is NOT a clean bool and is declared uint32_t)
//
// Callee EAX audit: 0x0043BBF0 always writes the whole of EAX before its final `mov al,1` (its upper bits come from its own inner call), 0x0042BE00 / 0x0042BDC0 end in
// `mov eax, esi`; none of them can return the caller's EAX, so plain calls are enough (no preload thunk).
// Verified in the function lab (tests/lab/ZGATE_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x51)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x53));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
