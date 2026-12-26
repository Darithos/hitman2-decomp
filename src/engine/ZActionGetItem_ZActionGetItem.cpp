// ZActionGetItem_ZActionGetItem -- 0x00484B10 -- constructor of ZActionGetItem (direct callers: CreateLnkAction at 0x00480AD5 / 0x00480B24, `push ...; push esi; push 7; mov ecx,eax; call`):
// store the five arguments and the class vtable pointer, clear the state field. Returns this.
//
//   void* __thiscall ZActionGetItem_ZActionGetItem(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,ecx`, all of EAX)
//
//   [this+4]  = a1 ;   [this+0xC]  = a2 ;   [this+0x10] = a3 ;   [this+8] = 0 ;   [this+0x14] = a4 ;   [this+0x18] = a5 ;   [this+0] = 0x0064B364 ;   return this ;
//
// The PS2 twin (ZActionGetItem(uint, ZLNKWHANDS*, ZIKHAND*, AnimHeader*, AnimHeader*)) agrees field for field: +4 id, +0xC hands, +0x10 ikhand, +0x14 / +0x18 the two anims, +8 = 0.
// The stores keep the original's order (no base-class constructor call: the vtable pointer is written last).
// Verified in the function lab (tests/lab/ZActionGetItem_ZActionGetItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZActionGetItem_ZActionGetItem(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::wr<uint32_t>(self, 4, a1);
    h2::wr<uint32_t>(self, 0xC, a2);
    h2::wr<uint32_t>(self, 0x10, a3);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x18, a5);
    h2::wr<uint32_t>(self, 0, 0x0064B364u);
    return self;
}

} // namespace h2::impl
