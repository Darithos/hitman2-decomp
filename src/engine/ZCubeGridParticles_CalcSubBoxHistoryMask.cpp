// ZCubeGridParticles::CalcSubBoxHistoryMask -- 0x00449580 -- zparticlebox.cpp: builds a 27-bit mask over the 3x3x3 neighbourhood of the cell a1 (a1 points at a record whose first word is the cell id).
//   id = *(uint16_t*)a1;  mask = 0x0FFFFFFF;
//   for (i = 0; i < 3; ++i) for (j = 0; j < 3; ++j) for (k = 0; k < 3; ++k) {          // bit index = i + 3*j + 9*k
//       r = 0x00449510(this, id, i - 1, j - 1, k - 1);                                  // thiscall, 4 stack args, RET 0x10: the neighbour record or 0
//       if (r != 0 && r != a1 && (int8_t)((uint8_t*)r)[2] < 0) mask &= ~(1u << bit);
//   }
//   return mask
//
//   uint32_t __thiscall ZCubeGridParticles_CalcSubBoxHistoryMask(void* this, const void* a1);   // RET 4; EAX = mask (a full write: `mov eax,[esp+0x1c]`)
// The neighbour lookup result is tested as a full EAX and used as a pointer, never returned (0x00449510 returns 0 or a pointer; see the limits: its early-out path `je 0x449579` is the null path).
// pad skipped in C++: 0x004495AA(6 bytes lea ebx,[ebx]) / 0x004495BF(1 nop) / 0x004495CD(3 bytes lea ecx,[ecx]). No globals.
// Verified in the function lab (tests/lab/ZCubeGridParticles_CalcSubBoxHistoryMask.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCubeGridParticles_CalcSubBoxHistoryMask(void* self, void* /*edx*/, const void* a1) {
    const uint32_t id = h2::rd<uint16_t>(a1, 0);
    const uint32_t a1v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1));
    uint32_t mask = 0x0FFFFFFFu;
    for (int32_t i = 0; i < 3; ++i) {
        for (int32_t j = 0; j < 3; ++j) {
            uint32_t bit = static_cast<uint32_t>(i + 3 * j);
            for (int32_t k = 0; k < 3; ++k, bit += 9) {
                const uint32_t r = h2::callThis<uint32_t>(0x00449510, self, id, static_cast<uint32_t>(i - 1), static_cast<uint32_t>(j - 1), static_cast<uint32_t>(k - 1));
                if (r != 0 && r != a1v && static_cast<int8_t>(h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 2)) < 0) mask &= ~(1u << bit);
            }
        }
    }
    return mask;
}

} // namespace h2::impl
