// ZBulletMarks_CreateBulletMark -- 0x0044D5C0 -- look up the mark manager registered for a bullet type and, when there is one, ask ZProjectMarks::CreateMark (0x0044C260) to make a mark.
//
//   uint32_t __thiscall ZBulletMarks_CreateBulletMark(void* this, uint32_t a1, uint32_t index, uint32_t a3);   // RET 0xC
//
//   obj = [this + 0x8D8 + index*4];                          // 32-bit pointer table, index = the second stack argument
//   if (obj == 0) return 0;                                   // EAX = obj = 0 (all of EAX)
//   return 0x0044C260(this /*ECX is passed on untouched*/, a1, obj, a3, 0);   // __thiscall in effect (0x0044C260 hands ECX to 0x0044C2A0), RET 0x10, 4 stack arguments
//
// EAX at the RET = the result of the 0x0044C260 call (it ends in `call 0x0044C2A0 ; add esp,0x10 ; ret 0x10`, and 0x0044C2A0 writes EAX = 0 on its only RET path: every jump to it comes
// after `test eax,eax; jz`); the callee writes all of EAX, so a plain call is exact.
// Only caller: 0x00486A16 (ShotImpact): `mov ecx,edi ; push float ; push [eax+0x40] ; push esi ; call`, so the arguments are (esi, [eax+0x40] = index, a float's bits).
// Verified in the function lab (tests/lab/ZBulletMarks_CreateBulletMark.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBulletMarks_CreateBulletMark(void* self, void* /*edx*/, uint32_t a1, uint32_t index, uint32_t a3) {
    const uint32_t obj = h2::rd<uint32_t>(self, 0x8D8u + index * 4u);
    if (obj == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0044C260, self, a1, obj, a3, 0u);
}

} // namespace h2::impl
