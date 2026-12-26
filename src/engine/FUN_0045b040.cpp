// FUN_0045b040 -- 0x0045B040 -- constructor of ZMovementAction (called by CreateMovementAction 0x0045F818 and by the derived constructor FUN_0052B2A0 at 0x0052B2AE): run the base constructor
// 0x00457BA0 with the two arguments, then set the vtable pointer 0x006467E0 and clear the byte at this+0x20. Returns this.
//
//   void* __thiscall FUN_0045b040(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00457BA0(this, a1, a2);                 // __thiscall, RET 8 (two stack arguments; pushed a2 first, a1 last); its result is dead
//   [this+0] = 0x006467E0 ; byte [this+0x20] = 0 ;
//   return this;
//
// Verified in the function lab (tests/lab/FUN_0045b040.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0045b040(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00457BA0, self, a1, a2);
    h2::wr<uint32_t>(self, 0, 0x006467E0u);
    h2::wr<uint8_t>(self, 0x20, 0u);
    return self;
}

} // namespace h2::impl
