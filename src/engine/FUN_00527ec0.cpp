// FUN_00527ec0 -- 0x00527EC0 -- constructor of ZHitmanBaseAction (the base of the ZHitmanAction* classes; callers: the constructors of ZHitmanActionPunch, Slash, ...): store the owner, set the vtable.
//
//   void* __thiscall FUN_00527ec0(void* this, void* owner);     // RET 4; EAX = this (`mov eax,ecx`, all of EAX)
//
//   this->[4] = owner;
//   this->[0] = 0x00659600;                     // vtable
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00527ec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00527ec0(void* self, void* /*edx*/, uint32_t owner) {
    h2::wr<uint32_t>(self, 4, owner);
    h2::wr<uint32_t>(self, 0, 0x00659600u);
    return self;
}

} // namespace h2::impl
