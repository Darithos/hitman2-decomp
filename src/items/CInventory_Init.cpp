// CInventory_Init -- 0x0049DC80 -- initialise the CInventory: call slot 3 of the embedded sub-object at this+0x76, register its reference table with the load stream unless flag bit 1 of
// this->0x08 is set, clear this+0x72 and run the message registration 0x0049DCC0. Referenced only from the vtable slot at 0x0064CF90 (no direct caller).
//
//   uint32_t __thiscall CInventory_Init(void* this, uint32_t a1 /*unused*/, void* stream);   // RET 8; EAX = the result of 0x0049DCC0 (all of EAX)
//
//   sub = this + 0x76;
//   sub->vf003();                                          // `mov eax,[esi+0x76] ; mov ecx,edi ; call [eax+0xc]` : slot 3 of the sub-object's own vtable, no stack argument, result dead
//   if (!(byte [this+8] & 2)) 0x005C10C0(stream /*ECX*/, sub);   // GetRefTab: __thiscall, one stack argument (the sub-object address), RET 4; result dead
//   [this+0x72] = 0;
//   return 0x0049DCC0(this);                               // RegisterMessages: __thiscall-shaped, no stack argument, plain RET; it loads EAX itself on its first instruction
//
// The first argument is not used (RET 8 pops it). Callee-EAX: 0x0049DCC0 starts with `mov eax,[0x006A8C64]` and its EAX is then whatever its last call left, never the caller's entry EAX,
// so a plain call returns the original's EAX exactly. The virtual call's result is dead (the next call overwrites EAX).
// Verified in the function lab (tests/lab/CInventory_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CInventory_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    void* const sub = static_cast<uint8_t*>(self) + 0x76;
    h2::vcall<uint32_t>(sub, 3);
    if ((h2::rd<uint8_t>(self, 8) & 2u) == 0u) h2::callThis<uint32_t>(0x005C10C0, stream, sub);
    h2::wr<uint32_t>(self, 0x72, 0u);
    return h2::callThis<uint32_t>(0x0049DCC0, self);
}

} // namespace h2::impl
