// ZDistCheck_Demote -- 0x00488250 -- ZDistCheck::Demote (action.cpp): move item `idx` to the lower edge of its distance section (swap its slot with the section's boundary slot) and shift the
// boundary of the section and of every lower section that shares the same boundary down by one.
//
//   uint32_t __thiscall ZDistCheck_Demote(void* this, int32_t idx);       // RET 4; EAX = the old boundary value b = [this+0x604+sec*4] (read right after the section lookup, never overwritten)
//
//   sec = 0x00488190(this, idx);                                           // __thiscall, 1 stack arg (RET 4), reads ECX: the section number of `idx`
//   b   = [this+0x604+sec*4];                                              // section upper boundary table (8 dwords at +0x604)
//   if (b != idx) { swap([this+4+idx*4], [this+4+b*4]); }                  // item table at +4: EBX = [b slot], EDX = [idx slot], then [idx slot] = EBX, [b slot] = EDX
//   for (k = sec-1; k > 0; --k) { v = [this+0x604+k*4]; if (v != [this+0x604+sec*4]) break; [this+0x604+k*4] = v - 1; }    // signed `jle` / `jg`
//   [this+0x604+sec*4] = [this+0x604+sec*4] - 1;
//   return b;
//
// Convention from the asm: `mov esi,ecx` (this), one stack argument read at [esp+0x10] after three pushes, `ret 4`. Direct callers (Ghidra xrefs): 0x0048853D (in Remove) and 0x0048848D (in UpdateSection); the PS2 twin
// (ZDistCheck::Demote(int)) shows the same shape and returns iVar1 = b, as here.
// PADDING INSIDE THE SIZE: `lea ebx,[ebx]` (6 bytes) at 0x0048828A, the loop-head alignment filler, EXECUTED by the original on the way into the loop; this C++ does not reproduce it (no observable effect).
// Verified in the function lab (tests/lab/ZDistCheck_Demote.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZDistCheck_Demote(void* self, void* /*edx*/, uint32_t idx) {
    const int32_t sec = static_cast<int32_t>(h2::callThis<uint32_t>(0x00488190, self, idx));
    const uint32_t b = h2::rd<uint32_t>(self, 0x604u + static_cast<uint32_t>(sec) * 4u);
    if (b != idx) {
        const uint32_t ebx = h2::rd<uint32_t>(self, 4u + b * 4u);
        const uint32_t edx = h2::rd<uint32_t>(self, 4u + idx * 4u);
        h2::wr<uint32_t>(self, 4u + idx * 4u, ebx);
        h2::wr<uint32_t>(self, 4u + b * 4u, edx);
    }
    int32_t k = sec - 1;
    if (k > 0) {
        do {
            const uint32_t v = h2::rd<uint32_t>(self, 0x604u + static_cast<uint32_t>(k) * 4u);
            if (v != h2::rd<uint32_t>(self, 0x604u + static_cast<uint32_t>(sec) * 4u)) break;
            h2::wr<uint32_t>(self, 0x604u + static_cast<uint32_t>(k) * 4u, v - 1u);
            --k;
        } while (k > 0);
    }
    const uint32_t last = h2::rd<uint32_t>(self, 0x604u + static_cast<uint32_t>(sec) * 4u);
    h2::wr<uint32_t>(self, 0x604u + static_cast<uint32_t>(sec) * 4u, last - 1u);
    return b;
}

} // namespace h2::impl
