// FUN_00525920 -- 0x00525920 -- constructor of ZHitmanActionPlaceItem (vtable 0x0065935C; destructor 0x00525960): run the base constructor 0x00527EC0 with the first argument, then store four
// constructor arguments into this+8, this+0x10, this+0xC, this+0x14 and the class vtable 0x0065935C into this[0]. Called once, from FUN_0051b230 (0x0051B294), `mov ecx,edi ; call`
// (0x1000000C = the action id as the first argument; the caller's two earlier pushes before its `call [eax+0x4c8]` stay on the stack as the last two arguments: the ctor reads five).
//
//   void* __thiscall FUN_00525920(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x14 = five stack arguments; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                               // __thiscall, one stack argument (RET 4); the callee's result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+8] = a4;  this[+0x10] = a2;  this[+0xC] = a1;  this[+0x14] = a3;  this[0] = 0x0065935C;   return this;
//
// Verified in the function lab (tests/lab/FUN_00525920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00525920(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x08, a4);
    h2::wr<uint32_t>(self, 0x10, a2);
    h2::wr<uint32_t>(self, 0x0C, a1);
    h2::wr<uint32_t>(self, 0x14, a3);
    h2::wr<uint32_t>(self, 0x00, 0x0065935Cu);
    return self;
}

} // namespace h2::impl
