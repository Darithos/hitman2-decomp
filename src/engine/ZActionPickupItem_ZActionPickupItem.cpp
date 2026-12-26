// ZActionPickupItem_ZActionPickupItem -- 0x004851B0 -- ZActionPickupItem constructor (the part that fills the fields; the base-class constructor is inlined away): store the four arguments and the vtable.
// Called by CreateLnkAction 0x00480C0A / 0x00480C52 (`new` result in ECX, four pushed arguments); the result is the object.
//
//   void* __thiscall ZActionPickupItem_ZActionPickupItem(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = this (`mov eax,ecx`, all of EAX)
//
//   this[+4] = a1 ; this[+8] = a2 ; this[+0xC] = a3 ; this[+0x10] = a4 ; this[+0] = 0x0064B3DC (the vtable) ; return this
//
// The stores are dwords in exactly this order (the original loads a1/a3 into ECX and a2/a4 into EDX in an interleaved pattern, which does not change the order of the stores).
// The PS2 twin (5 arguments; the PC build has no fifth) writes the same fields plus bool/AnimHeader fields the PC asm does not touch: the asm is authoritative.
// Verified in the function lab (tests/lab/ZActionPickupItem_ZActionPickupItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZActionPickupItem_ZActionPickupItem(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::wr<uint32_t>(self, 0x4, a1);
    h2::wr<uint32_t>(self, 0x8, a2);
    h2::wr<uint32_t>(self, 0xC, a3);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x0, 0x0064B3DCu);
    return self;
}

} // namespace h2::impl
