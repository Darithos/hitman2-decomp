// FUN_00523230 -- 0x00523230 -- constructor of ZHitmanActionStab (vtable 0x00659274, destructor 0x00523270): run the base constructor 0x00527EC0 (a1), store the other arguments, set the class vtable. Returns this.
//
//   void* __thiscall FUN_00523230(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a1);                       // __thiscall, one stack argument (RET 4, reads ECX first: `mov eax,ecx ; mov [eax+4],a1 ; mov [eax],0x659600`); its result is dead
//   [this+0x08] = a5;
//   [this+0x0C] = a6;
//   [this+0x10] = a3;
//   [this+0x14] = a4;
//   [this+0x18] = a2;

//   [this+0x00] = 0x00659274;                    // the class vtable, stored AFTER the base constructor's own vtable store
//   return this;
//
// Called from FUN_0051B160: direct calls, `ret 0x18` = 6 stack arguments. The stores read the arguments from the stack AFTER the call (not kept in registers across it).
// Verified in the function lab (tests/lab/FUN_00523230.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00523230(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    h2::callThis<uint32_t>(0x00527EC0, self, a1);
    h2::wr<uint32_t>(self, 0x08, a5);
    h2::wr<uint32_t>(self, 0x0C, a6);
    h2::wr<uint32_t>(self, 0x10, a3);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x18, a2);
    h2::wr<uint32_t>(self, 0x00, 0x00659274u);
    return self;
}

} // namespace h2::impl
