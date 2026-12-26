// ZSNDOBJ vtable slot 128 -- 0x004549B0 -- call 0x005BBFA0 on the object at this+8 with the arguments (0, 0x38003); the function's own two stack arguments are overwritten and ignored.
//
//   uint32_t __thiscall ZSNDOBJ_vf128(ZSNDOBJ* this, uint32_t /*ignored*/, uint32_t /*ignored*/);        // RET 8 (the jump target's RET 8)
//
//   mov ecx,[ecx+8] ; mov [esp+8],0x38003 ; mov [esp+4],0 ; jmp 0x005BBFA0         (a TAIL CALL, the callee pops the two argument slots)
//   return 0x005BBFA0(*(void**)(this+8), 0, 0x38003);                              // __thiscall, 2 stack arguments
//
// EAX AT THE RET: 0x005BBFA0 writes EAX on every path before its single `ret 8` (`mov eax,edi ; or eax,ebp` at 0x5BBFFB is reached by all paths), so the caller's EAX never leaks: a plain call is exact.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf128.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_vf128(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 0x8), 0u, 0x00038003u);
}

} // namespace h2::impl
