// FUN_00598080 -- 0x00598080 -- CMoveAlongPath helper (a1 float, a2 bool, a3 float): v = -1.0e38 (0xFE967699); if (a2 != 0) v = this->0x00598260(a3); return (this+0x4D)->0x005985F0(v, a1).
//
//   uint32_t __thiscall FUN_00598080(void* this, float a1, uint8_t a2, float a3);   // RET 12; EAX = the result of 0x005985F0 (writes the full EAX on both paths)
//
//   push ecx ; mov al,[esp+0xC](a2) ; test al,al ; push esi ; mov esi,ecx ; mov [esp+4],0xFE967699          ; the local float v lives in the pushed ecx slot
//   jz skip ; push a3 ; call 0x00598260 (thiscall, ECX = this, one stack float, RET 4, float result in ST0) ; fstp [v]
//   skip: push a1 ; push v ; lea ecx,[esi+0x4D] ; call 0x005985F0 (thiscall, two stack args (v, a1), RET 8) ; pop esi ; pop ecx ; ret 12
//
// The floats travel as raw 32-bit patterns (a3 is stored in memory through the x87 result of 0x00598260 exactly like the original's FSTP). a2 is tested as its low byte.
// Callee-EAX: 0x005985F0 ends in `mov eax,[esp+8]` / `mov eax,[esp+0xC]` (read from its asm), so a plain call returns its full EAX.
// Verified in the function lab (tests/lab/FUN_00598080.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598080(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t v = 0xFE967699u;
    if ((a2 & 0xFFu) != 0) {
        const float r = h2::callThis<float>(0x00598260, self, a3);
        std::memcpy(&v, &r, 4);
    }
    return h2::callThis<uint32_t>(0x005985F0, static_cast<uint8_t*>(self) + 0x4d, v, a1);
}

} // namespace h2::impl
