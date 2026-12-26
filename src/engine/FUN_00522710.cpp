// FUN_00522710 -- 0x00522710 -- constructor of ZHitmanActionAttachBomb (vtable 0x00659244; byte +0x2C cleared): run the base constructor 0x00527EC0 (a1), store the other arguments, set the class vtable. Returns this.
//
//   void* __thiscall FUN_00522710(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a1);                       // __thiscall, one stack argument (RET 4, reads ECX first: `mov eax,ecx ; mov [eax+4],a1 ; mov [eax],0x659600`); its result is dead
//   [this+0x08] = a2;
//   [this+0x14] = a4;
//   [this+0x0C] = a3;
//   [this+0x28] = a5;
//   byte [this+0x2C] = 0;
//   [this+0x00] = 0x00659244;                    // the class vtable, stored AFTER the base constructor's own vtable store
//   return this;
//
// Called from ClassCommand (2 sites): direct calls, `ret 0x14` = 5 stack arguments. The stores read the arguments from the stack AFTER the call (not kept in registers across it).
// Verified in the function lab (tests/lab/FUN_00522710.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00522710(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::callThis<uint32_t>(0x00527EC0, self, a1);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x28, a5);
    h2::wr<uint8_t>(self, 0x2C, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00659244u);
    return self;
}

} // namespace h2::impl
