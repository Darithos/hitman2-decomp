// ZMovementAnimation_ZMovementAnimation -- 0x0045B0F0 -- constructor of ZMovementAnimation (zmovement.cpp; PS2 `ZMovementAnimation(ZPlayer*, uint)`): run the ZMovementBase constructor
// 0x00457BA0 with the two arguments, then set the vtable 0x00646840. Returns this.
//
//   void* __thiscall ZMovementAnimation_ZMovementAnimation(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, written in full)
//
//   0x00457BA0(this, a1, a2);                 // ZMovementBase::ZMovementBase: __thiscall, TWO stack arguments (RET 8), `push a2 ; push a1 ; mov ecx,esi ; call`; its result is dead
//   [this+0] = 0x00646840 ; return this
//
// The call's argument order (checked against the asm: `mov eax,[esp+8]` = a2 and `mov ecx,[esp+8]` after `push esi` = a1; `push eax ; push ecx` -> a1 first on the stack) and the callee's
// RET 8 agree, and the PS2 twin passes the same two arguments. Caller: 0x0045F878 (CreateMovementAnimation: `push 1 ; push esi ; mov ecx,eax ; call`).
// Verified in the function lab (tests/lab/ZMovementAnimation_ZMovementAnimation.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementAnimation_ZMovementAnimation(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00457BA0, self, a1, a2);
    h2::wr<uint32_t>(self, 0, 0x00646840u);
    return self;
}

} // namespace h2::impl
