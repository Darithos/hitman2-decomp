// ZAnimDefsListRandom_ZAnimDefsListRandom -- 0x00457A90 -- constructor of ZAnimDefsListRandom: run the base-class constructor ZAnimDefsList::ZAnimDefsList (0x00457860), then set the derived
// vtable (0x00646610) and clear the field at this+0x74. Returns this. Called by FUN_004583F0 (0x0045840A / 0x00458415 / 0x00458420) and FUN_0052A350 (0x0052A38A).
//
//   void* __thiscall ZAnimDefsListRandom_ZAnimDefsListRandom(void* this);   // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00457860(this);                                   // __thiscall, no stack argument, plain RET (it writes its own vtable 0x00646600 at [this]); its result is dead
//   [this+0]    = 0x00646610 ;  [this+0x74] = 0         // in this order, AFTER the base constructor
//   return this
//
// Verified in the function lab (tests/lab/ZAnimDefsListRandom_ZAnimDefsListRandom.cpp): the base constructor is mocked and scribbles over [this+0] and [this+0x74] in some cases.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZAnimDefsListRandom_ZAnimDefsListRandom(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00457860, self);
    h2::wr<uint32_t>(self, 0x0, 0x00646610u);
    h2::wr<uint32_t>(self, 0x74, 0u);
    return self;
}

} // namespace h2::impl
