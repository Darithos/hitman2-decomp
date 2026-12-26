// ZHitmanActionBite_ZHitmanActionBite -- 0x00526B20 -- constructor of ZHitmanActionBite (vtable 0x00659434): run the base constructor 0x00527EC0 with the first argument, then store four
// constructor arguments into this+8, this+0x10, this+0xC, this+0x14 and the class vtable 0x00659434 into this[0]. Called once, from Bite (0x0050C497), `mov ecx,eax ; call` with five pushes
// (0x3F9 = the action id, then four values).
//
//   void* __thiscall ZHitmanActionBite_ZHitmanActionBite(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                               // __thiscall, one stack argument (RET 4); the callee's result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+8] = a1;  this[+0x10] = a4;  this[+0xC] = a2;  this[+0x14] = a3;  this[0] = 0x00659434;   return this;
//
// Verified in the function lab (tests/lab/ZHitmanActionBite_ZHitmanActionBite.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionBite_ZHitmanActionBite(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x08, a1);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x0C, a2);
    h2::wr<uint32_t>(self, 0x14, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00659434u);
    return self;
}

} // namespace h2::impl
