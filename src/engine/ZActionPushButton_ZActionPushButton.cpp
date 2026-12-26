// ZActionPushButton_ZActionPushButton -- 0x00484CF0 -- constructor of ZActionPushButton (zlnkwhandsactions.cpp; PS2 `ZActionPushButton(uint, ZLNKWHANDS*, ZIKHAND*, AnimHeader*)`):
// store the five arguments into the object and set its vtable 0x0064B3A0. Returns this.
//
//   void* __thiscall ZActionPushButton_ZActionPushButton(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,ecx`)
//
//   [this+4] = a1 ; [this+8] = a2 ; [this+0xC] = a3 ; [this+0x10] = a4 ; [this+0x14] = a5 ; [this+0] = 0x0064B3A0 ; return this
//
// The stores are in the original's order (this+4, +8, +0xC, +0x10, +0x14, then the vtable). Convention from the asm (ECX = this, five stack arguments, RET 0x14) and the two callers
// (0x00480B73 / 0x00480BC2 in CreateLnkAction: `push ..x4 ; push 5 (or 6) ; mov ecx,eax ; call`). The PS2 twin has only four parameters and other field offsets (+8 is
// zeroed there): another build, the PC asm is the spec (five stack arguments = the PC `RET 0x14`). EAX is `this`, written in full.
// Verified in the function lab (tests/lab/ZActionPushButton_ZActionPushButton.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZActionPushButton_ZActionPushButton(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::wr<uint32_t>(self, 4, a1);
    h2::wr<uint32_t>(self, 8, a2);
    h2::wr<uint32_t>(self, 0xC, a3);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x14, a5);
    h2::wr<uint32_t>(self, 0, 0x0064B3A0u);
    return self;
}

} // namespace h2::impl
