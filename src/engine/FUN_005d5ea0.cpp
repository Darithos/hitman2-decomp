// FUN_005d5ea0 -- 0x005D5EA0 -- property clearer (SDL script engine class, vtable data reference 0x00661078 only): set field +0xA0 (index 0) or +0xA4 (index 1) of the object at this+0xc to 0.
//
//   uint32_t __thiscall FUN_005d5ea0(void* this, uint32_t a1 /*index*/);   // RET 4; vtable slot only, no direct caller
//
//   switch (a1) { case 0: [[this+0xc]+0xA0] = 0; break;  case 1: [[this+0xc]+0xA4] = 0; break;  default: break; }
//
// EAX AT THE RET (all of it; the compiler left the switch variable in EAX):
//   a1 == 0 : EAX = 0                        (`sub eax,edx` with edx = 0 and the jz taken: EAX = a1 - 0 = 0)
//   a1 == 1 : EAX = [this+0xc]               (the object pointer: `mov eax,[ecx+0xc]`)
//   other   : EAX = a1 - 1                   (`sub eax,edx ; dec eax`)
// Verified in the function lab (tests/lab/FUN_005d5ea0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5ea0(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) {
        void* p = h2::rdp(self, 0xC);
        h2::wr<uint32_t>(p, 0xA0, 0u);
        return 0u;
    }
    if (a1 == 1u) {
        const uint32_t p = h2::rd<uint32_t>(self, 0xC);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0xA4, 0u);
        return p;
    }
    return a1 - 1u;
}

} // namespace h2::impl
