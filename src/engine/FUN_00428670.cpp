// FUN_00428670 -- 0x00428670 -- `a1 -= [this+4]` then `jmp 0x00428650`: turn a pointer into a pool offset and free that range (callers FUN_004280D0 0x00428100, 0x00428137:
// `mov ecx,[edi+0x14] ; push 0x70 / aligned size ; push ptr ; call`).
//
//   uint32_t __thiscall FUN_00428670(void* this, uint32_t a1, uint32_t a2);   // RET 8 (0x00428650 tail-jumps to 0x005B06D0, `ret 8`); EAX = the chain's EAX
//
//   return FUN_00428650(this, a1 - [this+4], a2);           // tail jump in the original; EDX is clobbered (`mov edx,[esp+4] ; sub edx,[ecx+4]`)
//
// EAX: the original never writes EAX, but 0x00428650 overwrites it first thing (`mov eax,[esp+8]`) and the end of the chain (0x005B06D0) writes it again, so the entry EAX is not visible:
// no entryEax. The jump target 0x00428650 is another function of this module (also reimplemented); here it is called at its address like any original callee, the lab runs the real one.
// Verified in the function lab (tests/lab/FUN_00428670.cpp): the end of the chain (0x005B06D0) is mocked at the jmp site 0x00428660 inside 0x00428650. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428670(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x00428650, self, a1 - h2::rd<uint32_t>(self, 4), a2);
}

} // namespace h2::impl
