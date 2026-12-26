// ZMovementBaseMove_GetActiveWalkDefsList -- 0x00458F20 -- returns the address of one of three embedded ZAnimDefsList members (+0x20, +0x94, +0x108) depending on the actor's state.
//
//   void* __thiscall GetActiveWalkDefsList(void* this);   // plain RET; EAX = this+0x20 / +0x94 / +0x108 (the LEA / MOV write all of EAX)
//   actor = [this+4];  r = actor->vtable[0x4FC/4 = 319]() ;            // no stack arguments (plain RET: the function has no stack cleanup); only its low byte AL is tested
//   list = this+0x20;
//   if (AL == 0 && ([[this+4] + 0x440] & 0x0400)) list = this+0x94;    // `test ah,4` of the dword at actor+0x440 = bit 10; [this+4] and the flags are re-read
//   return ([[this+4] + 0x440] & 0x0800) ? this+0x108 : list;          // `test ah,8` = bit 11
// The virtual call's EAX is not returned (EAX is overwritten by the LEA / MOV on every path), so a plain vcall is enough. Fully C++. Verified in tests/lab/ZMovementBaseMove_GetActiveWalkDefsList.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBaseMove_GetActiveWalkDefsList(void* self, void* /*edx*/) {
    uint8_t* list = (uint8_t*)self + 0x20;
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x04), 319);
    if ((uint8_t)r == 0) {
        if (h2::rd<uint32_t>(h2::rdp(self, 0x04), 0x440) & 0x0400u) list = (uint8_t*)self + 0x94;
    }
    if (h2::rd<uint32_t>(h2::rdp(self, 0x04), 0x440) & 0x0800u) return (uint32_t)(uintptr_t)((uint8_t*)self + 0x108);
    return (uint32_t)(uintptr_t)list;
}

} // namespace h2::impl
