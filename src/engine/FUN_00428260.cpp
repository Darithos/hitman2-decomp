// FUN_00428260 -- 0x00428260 -- geombuffer.cpp: map an element pointer `a` of a pool to the address of its slot in a table of 4-byte entries:
//   [this+0x5D] + 4 * (((a - [[this+0x14]+4]) / 0x70 signed) - ([this+0x28] / 0x70 unsigned)), or 0 when the element has the flag 0x08000000.
//
//   void* __thiscall FUN_00428260(void* this, uint32_t a);   // RET 4; EAX = the table address, or 0 (`xor eax,eax`), all 32 bits
//
//   if ([a+0x3C] & 0x08000000) return 0;
//   base = 0x00472240([this+0x14]);                  // __thiscall (ECX = [this+0x14]), plain RET, no stack argument: returns [ecx+4]
//   q1 = (int32_t)(a - base) / 0x70;                 // `imul 0x92492493 ... sar 6 ... +sign`: signed division by 112 rounding toward zero
//   q2 = [this+0x28] / 0x70u;                        // `mul 0x24924925 ... shr 1 ... shr 6`: unsigned division by 112 ([this+0x28] read AFTER the call)
//   return [this+0x5D] + 4 * (q1 - q2);              // `lea eax,[ecx+esi*4]`, 32-bit wrap
//
// Verified in the function lab (tests/lab/FUN_00428260.cpp), division boundaries driven. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428260(void* self, void* /*edx*/, uint32_t a) {
    if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 0x3C) & 0x08000000u) return 0u;
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x28);
    const int32_t q1 = static_cast<int32_t>(a - base) / 0x70;
    const uint32_t q2 = cnt / 0x70u;
    return h2::rd<uint32_t>(self, 0x5D) + (static_cast<uint32_t>(q1) - q2) * 4u;
}

} // namespace h2::impl
