// ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos -- 0x0052B900 -- constructor of ZHM2MovementGuideToMatPos: run the base constructor 0x00457BA0 with the two arguments, then set the
// fields and the vtable.
//
//   void* __thiscall ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00457BA0(this, a1, a2);                  // __thiscall, two stack arguments (RET 8), reads ECX first; its result is dead (EAX is overwritten by `mov eax,esi`)
//   [this+0x1C] = a1 ; [this] = 0x006597F8 ; byte [this+0x20] = 0 ; byte [this+0x25] = 1
//   return this;
//
// a1 is kept in EDI across the call (not re-read). No direct caller (vtable-driven creation): the convention comes from the asm (`mov esi,ecx`, two stack arguments read at
// [esp+8]/[esp+0xC] after two pushes, `ret 8`).
// Verified in the function lab (tests/lab/ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00457BA0, self, a1, a2);
    h2::wr<uint32_t>(self, 0x1C, a1);
    h2::wr<uint32_t>(self, 0, 0x006597F8u);
    h2::wr<uint8_t>(self, 0x20, 0u);
    h2::wr<uint8_t>(self, 0x25, 1u);
    return self;
}

} // namespace h2::impl
