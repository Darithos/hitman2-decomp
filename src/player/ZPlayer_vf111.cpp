// ZPlayer::vf111 -- 0x0045BEC0 -- base-class call (ZLNKOBJ vf111), then reset the flags of two linked objects.
//
//   uint32_t __thiscall ZPlayer_vf111(ZPlayer* this, void* arg);                        // RET 4; EAX = the result of the LAST call (0x005BBFA0), see below
//
//   0x0047C4C0(this, arg)                          (ZLNKOBJ::vf111, __thiscall RET 4; result ignored)
//   0x005BBFA0([this+8], 0, 1)                     (__thiscall RET 8 = 2 stack args: C order (0, 1); result ignored)
//   o = this.vf9()                                 (vtable offset 0x24, no stack args; returns a pointer that is dereferenced next)
//   return 0x005BBFA0([o+8], 0, 1)
//
// EAX AT THE RET: the result of the final 0x005BBFA0. That callee ALWAYS writes EAX (every path passes `mov eax,edi; or eax,ebp` at 0x005BBFFB before its RET 8), so a plain
// call returns exactly what the original returns.
// Verified in the function lab (tests/lab/ZPlayer_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf111(void* self, void* /*edx*/, void* arg) {
    h2::callThis<uint32_t>(0x0047C4C0, self, arg);
    h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0u, 1u);
    const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(o, 8), 0u, 1u);
}

} // namespace h2::impl
