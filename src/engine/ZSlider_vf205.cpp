// ZSlider vtable slot 205 -- 0x004C3100 -- normalise the fifth stack argument's low byte to 0/1 (upper 24 bits kept) and tail-jump to 0x004BF0A0 (ZCONTROL_vf105), which in turn tail-jumps to
// 0x0043F9A0 (ZGROUP_vf105).
//
//   uint32_t __thiscall ZSlider_vf205(ZSlider* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);    // RET 0x14 (the chain's RET 0x14); EAX = the callee's EAX
//
//   mov eax,[esp+0x14] ; test eax,eax ; setnz al ; mov [esp+0x14],eax ; jmp 0x004BF0A0
//   a5' = (a5 & 0xFFFFFF00) | (a5 != 0);                    // the WHOLE dword is tested, only AL is replaced (so a5 = 0x100 becomes 0x101, a5 = 2 becomes 1)
//   return 0x004BF0A0(this, a1, a2, a3, a4, a5');            // __thiscall, five stack arguments (4BF0A0 is `mov eax,[esp+0x14] ; mov [esp+0x14],eax ; jmp 0x0043F9A0`)
//
// EAX AT THE RET: the chain ends in 0x0043F9A0, whose `ret 0x14` is preceded by `mov eax,edi` and which starts with `mov eax,[esp+0x10]`: it never returns the caller's EAX, so a plain call is exact.
// Verified in the function lab (tests/lab/ZSlider_vf205.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf205(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t flag = (a5 & 0xFFFFFF00u) | (a5 != 0u ? 1u : 0u);
    return h2::callThis<uint32_t>(0x004BF0A0, self, a1, a2, a3, a4, flag);
}

} // namespace h2::impl
