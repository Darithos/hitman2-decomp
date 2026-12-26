// ZPathfinder3 vtable slot 7 -- 0x00598F70 -- two helper calls on this, then a TAIL CALL of the big setup routine 0x00599AB0.
//
//   uint32_t __thiscall ZPathfinder3_vf007(ZPathfinder3* this);   // plain RET, no stack arguments; EAX = the EAX of 0x00599AB0
//
//   0x0043BC70(this)        (__thiscall, no stack args; can return without writing EAX; result ignored)
//   0x00598F40(this)        (__thiscall, no stack args; result ignored, it ends with `mov [esi+0x90],ax`)
//   mov ecx,esi ; pop esi ; jmp 0x00599AB0
//   return callThis(0x00599AB0, this);
//
// EAX AT THE RET: 0x00599AB0 starts with `sub esp,0x58; mov eax,[0x006A8C64]` and ends in `mov [esi+0x2d],ebx` / `ret`: every EAX at its ret was written by itself, so the results of the two earlier
// calls (0x0043BC70 is a partial-EAX callee, but its result is dead) never reach the caller: no entryEax needed.
// Verified in the function lab (tests/lab/ZPathfinder3_vf007.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf007(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043BC70, self);
    h2::callThis<uint32_t>(0x00598F40, self);
    return h2::callThis<uint32_t>(0x00599AB0, self);
}

} // namespace h2::impl
