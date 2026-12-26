// FUN_0052c220 -- 0x0052C220 -- constructor of ZHM2MovementDialog: run the base constructor 0x004583F0 with the two arguments, then store a1 and set the vtable.
//
//   void* __thiscall FUN_0052c220(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004583F0(this, a1, a2);                  // __thiscall, two stack arguments (RET 8), reads ECX first; its result is dead (EAX is overwritten by `mov eax,esi`)
//   [this+0x244] = a1 ; [this] = 0x006598C0
//   return this;
//
// a1 is kept in EDI across the call (not re-read). No direct caller (vtable-driven creation): the convention comes from the asm (`mov esi,ecx`, two stack arguments read at
// [esp+8]/[esp+0xC] after two pushes, `ret 8`).
// Verified in the function lab (tests/lab/FUN_0052c220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0052c220(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x004583F0, self, a1, a2);
    h2::wr<uint32_t>(self, 0x244, a1);
    h2::wr<uint32_t>(self, 0, 0x006598C0u);
    return self;
}

} // namespace h2::impl
