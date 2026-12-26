// ZGEOM vtable slot 39 -- 0x0043D120 -- tail-call thunk: ECX = this->0x8 (the object at +8), then `jmp 0x005BCED0`.
//
//   uint32_t __thiscall ZGEOM_vf039(ZGEOM* this, void* a1, void* a2);        // the jump target's RET 8; EAX = the callee's EAX
//
//   mov ecx,[ecx+8] ; jmp 0x005BCED0            (a TAIL CALL: the callee's RET 8 is this function's RET, its EAX is ours)
//   return callThis(0x005BCED0, this->0x8, a1, a2);
//
// The callee (0x005BCED0) writes EAX on every path before its first ret (checked in its asm), so a plain call returns the same EAX as the original.
// Verified in the function lab (tests/lab/ZGEOM_vf039.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf039(void* self, void* /*edx*/, void* a1, void* a2) {
    return h2::callThis<uint32_t>(0x005BCED0, rdp(self, 0x8), a1, a2);
}

} // namespace h2::impl
