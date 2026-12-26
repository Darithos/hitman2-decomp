// FUN_00526750 -- 0x00526750 -- constructor of ZHitmanActionPickLock (vtable 0x006593EC; destructor 0x00526790): run the base constructor 0x00527EC0 with the first argument, then store four
// constructor arguments into this+8, this+0x10, this+0xC, this+0x14 and the class vtable 0x006593EC into this[0]. Called from UpdateHitmanActions (0x0051AFBC and 0x0051B00F), `mov ecx,eax ; call`
// with five pushes (0x1000000F = the action id, ESI = the hitman, [esi+0x113A], [esi+0xE3C], 2).
//
//   void* __thiscall FUN_00526750(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                               // __thiscall, one stack argument (RET 4); the callee's result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+8] = a3;  this[+0x10] = a2;  this[+0xC] = a1;  this[0] = 0x006593EC;  this[+0x14] = a4;   return this;
//
// Verified in the function lab (tests/lab/FUN_00526750.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00526750(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x10, a2);
    h2::wr<uint32_t>(self, 0x0C, a1);
    h2::wr<uint32_t>(self, 0x00, 0x006593ECu);
    h2::wr<uint32_t>(self, 0x14, a4);
    return self;
}

} // namespace h2::impl
