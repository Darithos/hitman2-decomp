// ZActionSwapItems::ZActionSwapItems -- 0x00485460 -- constructor (vtable 0x0064B414): store the four arguments, clear this+8, set the vtable. Returns this.
//
//   void* __thiscall ZActionSwapItems_ZActionSwapItems(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10 (callers 0x00480D7D / 0x00480DC5 in CreateLnkAction)
//
//   [this+4] = a1 ; [this+0xC] = a2 ; [this+8] = 0 ; [this+0x10] = a3 ; [this+0x14] = a4 ; [this] = 0x0064B414 ;
//   return this ;                               // `mov eax,ecx` first, EAX never changes (all of EAX)
//
// PS2 twin disagreement: the PS2 constructor takes FIVE arguments (uint, ZLNKWHANDS*, ZIKHAND*, ZIKHAND*, AnimHeader*) and stores the second at +8; the PC build has `RET 0x10` (four arguments)
// and writes 0 to +8. The PC asm is followed.
// Verified in the function lab (tests/lab/ZActionSwapItems_ZActionSwapItems.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZActionSwapItems_ZActionSwapItems(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x0C, a2);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x10, a3);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x00, 0x0064B414u);
    return self;
}

} // namespace h2::impl
