// ZSNDOBJ vtable slot 47 -- 0x00454DE0 -- pure tail-call thunk: `mov eax,[esp+4] ; mov [esp+4],eax ; jmp 0x0043D270` (ZGEOM_vf047, the visibility/flag setter).
//
//   uint32_t __thiscall ZSNDOBJ_vf047(ZSNDOBJ* this, uint32_t a);                // RET 4 (the jump target's); EAX = the callee's EAX
//
//   return 0x0043D270(this, a);                                                   // __thiscall, one stack argument
//
// EAX AT THE RET: 0x0043D270 loads `mov eax,[ecx+0x14]` before any of its `ret 4` paths (after the argument test), so every path ends with a full write of EAX: the caller's EAX never leaks.
// A plain call is exact.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf047.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_vf047(void* self, void* /*edx*/, uint32_t a) {
    return h2::callThis<uint32_t>(0x0043D270, self, a);
}

} // namespace h2::impl
