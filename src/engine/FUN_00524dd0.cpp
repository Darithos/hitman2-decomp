// FUN_00524dd0 -- 0x00524DD0 -- constructor of a ZHitmanAction subclass (vtable 0x006592E4; destructor FUN_00524e00): run the base constructor 0x00527EC0 with the first argument, then store three
// constructor arguments into this+0x10, this+8, this+0xC and the class vtable 0x006592E4 into this[0]. Called once, from FUN_0051a840 (0x0051A887), `mov ecx,eax ; call` with four pushes
// (0x10000005 = the action id, a hitman-side value, ESI = the hitman, the dword at [esi+0xE4C]).
//
//   void* __thiscall FUN_00524dd0(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0x10; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                               // __thiscall, one stack argument (RET 4); the callee's result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+0x10] = a1;  this[+8] = a2;  this[+0xC] = a3;  this[0] = 0x006592E4;   return this;
//
// Verified in the function lab (tests/lab/FUN_00524dd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00524dd0(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x10, a1);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x00, 0x006592E4u);
    return self;
}

} // namespace h2::impl
