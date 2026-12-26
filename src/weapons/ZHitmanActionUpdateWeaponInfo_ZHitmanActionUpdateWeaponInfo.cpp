// ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo -- 0x00527200 -- constructor of ZHitmanActionUpdateWeaponInfo: run the base/parent constructor 0x00527EC0 with the first argument, store the remaining
// arguments and set the vtable to 0x00659480. Returns this.
//
//   void* __thiscall ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a1);                           // __thiscall, RET 0x4 (1 stack argument); its result is not used
//   this[+0x08] = a3;  this[+0x0C] = a2;
//   this[+0x00] = 0x00659480;                       // vtable
//   return this;
//
// Verified in the function lab (tests/lab/ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00527EC0, self, a1);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x0C, a2);
    h2::wr<uint32_t>(self, 0x00, 0x00659480u);
    return self;
}

} // namespace h2::impl
