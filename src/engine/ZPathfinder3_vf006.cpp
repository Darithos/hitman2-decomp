// ZPathfinder3 vtable slot 6 -- 0x00599130 -- read the pathfinder from a load stream: base part (ZGEOM), one int into +0x74, then the sub-object at +0x78.
//
//   uint32_t __thiscall ZPathfinder3_vf006(ZPathfinder3* this, ZLoadGame* stream);       // RET 4; EAX depends on the path, see below
//
// r = 0x0043BC30(this, stream)                       (ZGEOM_vf006, __thiscall, RET 4; only AL is tested)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX, in full; the real callee always ends in `mov al,1`, so this exit is not reachable in the game)
// 0x0042BDE0(stream, this + 0x74)                    (operator>>(int*): __thiscall, RET 4; reads one int into this+0x74)
// r2 = 0x005996B0(dword [this + 0x78], stream)       (__thiscall on the SUB-OBJECT pointer stored at this+0x78, RET 4; the pointer is read AFTER the 0x0042BDE0 call)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1`: only AL is written, the upper bytes are those of the last call's EAX)
//
// EAX AT THE RET: success -> (r2 & 0xFFFFFF00) | 1; failure -> r unchanged.
// Callee EAX audit (leaky() on each callee = False; read by hand):
//   0x0043BC30 begins `push esi ; mov esi,ecx ; ... call 0x0042BDE0` and re-loads EAX (`mov eax,[esp+0xc]`) before its `mov al,1`: its EAX never depends on the entry EAX.
//   0x005996B0 writes EAX (`lea eax,[esi+8]`, `mov eax,[edi]`, ...) before its `mov al,1`; no path reaches that `ret` with the entry EAX. So no entryEax / preload thunk is needed.
// Verified in the function lab (tests/lab/ZPathfinder3_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x74)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x005996B0, rdp(self, 0x78), stream);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
