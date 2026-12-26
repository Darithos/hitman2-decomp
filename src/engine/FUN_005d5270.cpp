// FUN_005d5270 -- 0x005D5270 -- vtable method (slot at 0x00660FF4): call 0x005DC730 (a thunk into the script loader 0x005D73D0, `loadProcess`) on this->[0xC]->[4] with (a1, a2, 0, 0)
// and, when a3 is non-zero and a result came back, store a3 into result+0x1A.
//
//   uint32_t __thiscall FUN_005d5270(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = the result of 0x005DC730 (kept in EAX through the tests)
//
//   r = 0x005DC730(this->[0xC]->[4], a1, a2, 0, 0)          ; __thiscall, FOUR stack arguments (pushed 0, 0, a2, a1): 0x005DC730 reads ECX and ends in `jmp 0x005D73D0` (`RET 0x10`)
//   if (a3 != 0 && r != 0) *(uint32_t*)(r + 0x1A) = a3;     ; a3 is re-read from the stack after the call (the stack is not touched by the callee)
//   return r;
//
// EAX at the RET is the call result in all paths (`test ecx,ecx` / `test eax,eax` do not write it). The callee ends in `mov eax,esi` on its only path (loadProcess, 0x005D73D0), so it
// writes the full EAX: a plain call is enough (callee-EAX checked). No caller (vtable data reference only): the arity comes from the asm (`RET 0xC`, three stack reads).
// Verified in the function lab (tests/lab/FUN_005d5270.cpp; 0x005DC730 mocked with FOUR stack arguments). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5270(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    void* inner = h2::rdp(h2::rdp(self, 0xC), 4);
    const uint32_t r = h2::callThis<uint32_t>(0x005DC730, inner, a1, a2, 0u, 0u);
    if (a3 != 0u && r != 0u) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x1A, a3);
    return r;
}

} // namespace h2::impl
