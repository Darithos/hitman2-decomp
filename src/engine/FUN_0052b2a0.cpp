// FUN_0052b2a0 -- 0x0052B2A0 -- constructor of ZHM2MovementAction: run the base constructor 0x0045B040 with the two arguments, then set the fields and the vtable.
//
//   void* __thiscall FUN_0052b2a0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0045B040(this, a1, a2);                  // __thiscall, two stack arguments (RET 8), reads ECX first; its result is dead (EAX is zeroed right after)
//   [this+0x8B] = 0 ; [this+0x21] = a1 ; [this+0x87] = 0 ; [this] = 0x00659798 ; byte [this+0x86] = 1
//   return this;
//
// a1 is kept in EDI across the call (not re-read). Unaligned dword stores at +0x21, +0x87, +0x8B. No direct caller (vtable-driven creation): the convention comes from the asm
// (`mov esi,ecx`, two stack arguments read at [esp+8]/[esp+0xC] after two pushes, `ret 8`).
// Verified in the function lab (tests/lab/FUN_0052b2a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0052b2a0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0045B040, self, a1, a2);
    h2::wr<uint32_t>(self, 0x8B, 0u);
    h2::wr<uint32_t>(self, 0x21, a1);
    h2::wr<uint32_t>(self, 0x87, 0u);
    h2::wr<uint32_t>(self, 0, 0x00659798u);
    h2::wr<uint8_t>(self, 0x86, 1u);
    return self;
}

} // namespace h2::impl
