// ZActionDropItem_ZActionDropItem -- 0x004852E0 -- constructor of ZActionDropItem: stores five constructor arguments into this+4..+0x14 and the class vtable 0x0064B3F8 into this[0].
// Called once, from CreateLnkAction (0x00480D35), with ECX = the freshly allocated object.
//
//   void* __thiscall ZActionDropItem_ZActionDropItem(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,ecx`, all of EAX)
//
//   this[+4] = a1; this[+8] = a2; this[+0xC] = a3; this[+0x10] = a4; this[+0x14] = a5; this[0] = 0x0064B3F8;   return this;
//
// No calls, no globals. Verified in the function lab (tests/lab/ZActionDropItem_ZActionDropItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZActionDropItem_ZActionDropItem(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x14, a5);
    h2::wr<uint32_t>(self, 0x00, 0x0064B3F8u);
    return self;
}

} // namespace h2::impl
