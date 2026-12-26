// ZProjectMarks_RemoveActive -- 0x0044D360 -- append a mark to the active list ([this+0x48], count at +0x30) and then release it through 0x0044D0F0.
//
//   uint32_t __thiscall ZProjectMarks_RemoveActive(void* this, uint32_t a);       // RET 4 (the tail jump's target pops the argument)
//
//   i = [this+0x30];  arr = [this+0x48];
//   arr[i] = a;                                   // [esi+edx*4] = eax (32-bit pointer table)
//   [this+0x30] = [this+0x30] + 1;                // `inc dword ptr [ecx+0x30]`: re-read after the store (arr may alias the object)
//   [esp+4] = a;  jmp 0x0044D0F0;                 // tail call, ECX = this: return 0x0044D0F0(this, a)
//
// 0x0044D0F0: __thiscall, one stack argument, RET 4; it overwrites EAX at its start (`mov eax,[0x6A8C64]`), so entry EAX is dead and its result (the last virtual call's) is its own business: a plain call
// returns exactly what the original tail jump leaves. The direct `jmp 0x0044D0F0` is a tail call: implemented as `return callThis(...)`.
// Only caller 0x0044D203 (UpdateActiveMarks).
// Verified in the function lab (tests/lab/ZProjectMarks_RemoveActive.cpp, including the case where arr[i] is the count field itself). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZProjectMarks_RemoveActive(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t i = h2::rd<uint32_t>(self, 0x30);
    void* const arr = h2::rdp(self, 0x48);
    h2::wr<uint32_t>(arr, i * 4u, a);
    h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(self, 0x30) + 1u);
    return h2::callThis<uint32_t>(0x0044D0F0, self, a);
}

} // namespace h2::impl
