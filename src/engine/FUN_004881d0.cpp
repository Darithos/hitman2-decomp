// FUN_004881d0 -- 0x004881D0 -- unnamed mirror-image sibling of ZDistCheck_Demote in the same class (action.cpp; the name is unknown, nothing is assumed about it): move item `idx` to the upper edge of its distance section (swap its slot with the slot after the
// section's lower boundary), shift the boundary of the section and of every higher section that shares it up by one, and reset the section's weight to 1.0f.
//
//   uint32_t __thiscall FUN_004881d0(void* this, uint32_t idx);        // RET 4; EAX = EBX = [this+0x600+sec*4] + 1 (full dword, `mov eax,ebx` at the end)
//
//   sec = 0x00488190(this, idx);                                         // __thiscall, 1 stack arg (RET 4), reads ECX: the section number
//   t   = [this+0x600+sec*4] + 1;
//   if (t != idx) { EDX = [this+4+t*4]; ECX = [this+4+idx*4]; [this+4+idx*4] = EDX; [this+4+t*4] = ECX; }    // swap
//   for (k = sec+1; k < 8; ++k) { v = [this+0x604+k*4]; if (v != [this+0x600+sec*4]) break; [this+0x604+k*4] = v + 1; }    // signed `jge` exit; `lea ebx,[ebx]` filler before the loop
//   [this+0x600+sec*4] += 1;
//   [this+0x620+sec*4] = 0x3F800000;                                     // 1.0f
//   return t;
//
// Convention from the asm: `mov esi,ecx`, one stack argument ([esp+0x10] after three pushes), `ret 4`. No direct caller (vtable-less, found by the queue as the sibling of Demote).
// PADDING INSIDE THE SIZE: `lea ebx,[ebx]` (6 bytes) at 0x0048820A, the loop-head alignment filler, EXECUTED by the original on the way into the loop; this C++ does not reproduce it (no effect).
// Verified in the function lab (tests/lab/FUN_004881d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004881d0(void* self, void* /*edx*/, uint32_t idx) {
    const uint32_t sec = h2::callThis<uint32_t>(0x00488190, self, idx);
    const uint32_t t = h2::rd<uint32_t>(self, 0x600u + sec * 4u) + 1u;
    if (t != idx) {
        const uint32_t edx = h2::rd<uint32_t>(self, 4u + t * 4u);
        const uint32_t ecx = h2::rd<uint32_t>(self, 4u + idx * 4u);
        h2::wr<uint32_t>(self, 4u + idx * 4u, edx);
        h2::wr<uint32_t>(self, 4u + t * 4u, ecx);
    }
    int32_t k = static_cast<int32_t>(sec) + 1;
    if (k < 8) {
        do {
            const uint32_t v = h2::rd<uint32_t>(self, 0x604u + static_cast<uint32_t>(k) * 4u);
            if (v != h2::rd<uint32_t>(self, 0x600u + sec * 4u)) break;
            h2::wr<uint32_t>(self, 0x604u + static_cast<uint32_t>(k) * 4u, v + 1u);
            ++k;
        } while (k < 8);
    }
    const uint32_t cur = h2::rd<uint32_t>(self, 0x600u + sec * 4u);
    h2::wr<uint32_t>(self, 0x600u + sec * 4u, cur + 1u);
    h2::wr<uint32_t>(self, 0x620u + sec * 4u, 0x3F800000u);
    return t;
}

} // namespace h2::impl
