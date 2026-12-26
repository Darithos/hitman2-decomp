// ZPathfinder3 vtable slot 5 -- 0x005990F0 -- write the pathfinder to a save stream: base part (ZGEOM), one int, then the sub-object at +0x78.
//
//   uint32_t __thiscall ZPathfinder3_vf005(ZPathfinder3* this, ZSaveGame* stream);       // RET 4; EAX depends on the path, see below
//
// r = 0x0043BBF0(this, stream)                       (ZGEOM_vf005, __thiscall, RET 4; only AL is tested)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX, in full; the real callee always ends in `mov al,1`, so this exit is not reachable in the game)
// 0x0042BDC0(stream, dword [this + 0x74])            (operator<<(int): __thiscall, RET 4)
// r2 = 0x00599660(dword [this + 0x78], stream)       (__thiscall on the SUB-OBJECT pointer stored at this+0x78, RET 4; the pointer is read AFTER the 0x0042BDC0 call)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1`: only AL is written, the upper bytes are those of the last call's EAX)
//
// EAX AT THE RET: success -> (r2 & 0xFFFFFF00) | 1; failure -> r unchanged.
// Callee EAX audit (python -I tools/audit_callee_eax.py machinery, leaky() on each callee = False; read by hand):
//   0x0043BBF0 begins `mov eax,[esi+0x14]` and ends `call 0x0042BDC0 ; mov al,1` (0x0042BDC0 ends `mov eax,esi`): its EAX never depends on the entry EAX.
//   0x00599660 begins `mov eax,[esi+4]`, calls the stream's slot 4 and ends `mov al,1`; the stream is a ZSaveGame whose slot 4 is 0x0042AE50 -> 0x0042AAD0 (single `ret 8` after `mov eax,edx`):
//   its EAX never depends on the entry EAX either. So no entryEax / preload thunk is needed.
// Verified in the function lab (tests/lab/ZPathfinder3_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x74));
    const uint32_t r2 = h2::callThis<uint32_t>(0x00599660, rdp(self, 0x78), stream);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
