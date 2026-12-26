// ZPathfinder3 vtable slot 82 -- 0x00598F90 -- one helper call, one virtual call, then a TAIL CALL of 0x00598F40.
//
//   uint32_t __thiscall ZPathfinder3_vf082(ZPathfinder3* this);   // plain RET, no stack arguments; EAX = the EAX of 0x00598F40
//
//   0x00455290(this)                          (__thiscall, no stack args; a partial-EAX callee, result ignored)
//   this->vf62(0x10, 0)                       ([vt+0xF8]; pushes 0 then 0x10, so the first argument is 0x10; result ignored; vtable re-read after the first call)
//   mov ecx,esi ; pop esi ; jmp 0x00598F40
//   return callThis(0x00598F40, this);
//
// EAX AT THE RET: 0x00598F40 starts with `mov eax,[0x006A8C64]` and ends with the result of 0x004206E0 (also stored to [esi+0x90] as AX): it writes EAX before its only ret, so the earlier results
// never matter: no entryEax needed.
// Verified in the function lab (tests/lab/ZPathfinder3_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00455290, self);
    h2::vcall<uint32_t>(self, 0xf8 / 4, 0x10u, 0u);
    return h2::callThis<uint32_t>(0x00598F40, self);
}

} // namespace h2::impl
