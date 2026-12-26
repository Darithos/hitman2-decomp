// FUN_005d5e70 -- 0x005D5E70 -- property setter (SDL script engine class, vtable data reference 0x00661074 only): store a2 into field +0xA0 (index 0) or +0xA4 (index 1) of the object at this+0xc.
//
//   uint32_t __thiscall FUN_005d5e70(void* this, uint32_t a1 /*index*/, uint32_t a2 /*value*/);   // RET 8; vtable slot only, no direct caller
//
//   switch (a1) { case 0: [[this+0xc]+0xA0] = a2; break;  case 1: [[this+0xc]+0xA4] = a2; break;  default: break; }
//
// EAX AT THE RET (all of it, the compiler left the switch variable in EAX):
//   a1 == 0 : EAX = a2                       (`mov eax,[esp+8]` is the last write)
//   a1 == 1 : EAX = [this+0xc]               (the object pointer: `mov eax,[ecx+0xc]`)
//   other   : EAX = a1 - 1                   (`sub eax,0 ; dec eax`: the switch bias)
// Verified in the function lab (tests/lab/FUN_005d5e70.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5e70(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (a1 == 0u) {
        void* p = h2::rdp(self, 0xC);
        h2::wr<uint32_t>(p, 0xA0, a2);
        return a2;
    }
    if (a1 == 1u) {
        const uint32_t p = h2::rd<uint32_t>(self, 0xC);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0xA4, a2);
        return p;
    }
    return a1 - 1u;
}

} // namespace h2::impl
