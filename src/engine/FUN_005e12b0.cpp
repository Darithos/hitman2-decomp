// FUN_005e12b0 -- 0x005E12B0 -- (opaquetype_string) ask a1 for an element count, then append that many 8-byte elements to the array at [this+0xc], one 0x005EAD10 call each.
//
//   uint32_t __thiscall FUN_005e12b0(void* this, void* a1, uint32_t a2);   // RET 8, ECX = this
//   slot = the stack slot of the argument a1 (the original passes ITS ADDRESS and a callee overwrites it with the count; a1 itself was read into EBX first)
//   vcall(a1, slot 0x5C/4 = 23, &slot);              // call [[a1]+0x5c], ECX = a1, one stack arg (the address of the slot), result dead
//   0x005E1310(this+0xc, &slot);                     // __thiscall, RET 4, result dead; writes the count into slot
//   for (i = 0; i < slot (unsigned); ++i) {          // the slot is re-read after every call
//       e = [this+0x14]; p = [this+0xc] + e*8; [this+0x14] = e + 1;
//       0x005EAD10(ECX = p, a1, a2, 0);              // __thiscall, RET 12
//   }
//   return slot;                                     // EAX = the slot value (0 when no iteration: `mov eax,[esp+..]` before the test)
//
// pad: none inside the size. Verified in the function lab (tests/lab/FUN_005e12b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e12b0(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    void* const obj = a1;
    uint32_t slot = (uint32_t)(uintptr_t)a1;
    h2::vcall<uint32_t>(obj, 0x5c / 4, (uint32_t)(uintptr_t)&slot);
    h2::callThis<uint32_t>(0x005E1310, (const void*)((uint8_t*)self + 0xc), (uint32_t)(uintptr_t)&slot);
    uint32_t i = 0;
    if (slot != 0) {
        do {
            void* const arr = (uint8_t*)self + 0xc;
            const uint32_t e = h2::rd<uint32_t>(arr, 8);
            const uint32_t p = h2::rd<uint32_t>(arr, 0) + e * 8u;
            h2::wr<uint32_t>(arr, 8, e + 1u);
            h2::callThis<uint32_t>(0x005EAD10, (void*)(uintptr_t)p, (uint32_t)(uintptr_t)obj, a2, 0u);
            ++i;
        } while (i < slot);
    }
    return slot;
}

} // namespace h2::impl
