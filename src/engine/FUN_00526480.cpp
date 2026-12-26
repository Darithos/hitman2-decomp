// FUN_00526480 -- 0x00526480 -- constructor of ZHitmanActionTakePicture (vtable 0x006593A4; destructor 0x005264B0): run the base constructor 0x00527EC0 with the first argument, then store two
// constructor arguments into this+8 and this+0xC and the class vtable 0x006593A4 into this[0]. Callers: AddAction (0x005172B0) and ControlSpecialItems (0x0051D18F), `mov ecx,eax ; call`
// with three pushes (0x10000012 = the action id, the hitman, the dword [esi+0xE10]).
//
//   void* __thiscall FUN_00526480(void* this, uint32_t a0, uint32_t a1, uint32_t a2);   // RET 0xC; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                               // __thiscall, one stack argument (RET 4); the callee's result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+8] = a2;  this[+0xC] = a1;  this[0] = 0x006593A4;   return this;
//
// Verified in the function lab (tests/lab/FUN_00526480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00526480(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a1);
    h2::wr<uint32_t>(self, 0x00, 0x006593A4u);
    return self;
}

} // namespace h2::impl
