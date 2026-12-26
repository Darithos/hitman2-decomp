// ZHM2CameraClass constructor -- 0x004ED1F0 -- run the base constructor 0x0042FED0 with the same three arguments, then clear three fields and set the ZHM2CameraClass vtable.
//
//   ZHM2CameraClass* __thiscall ZHM2CameraClass_ctor(ZHM2CameraClass* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0042FED0(this, a1, a2, a3)        (__thiscall, RET 12; the arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x192 = 0;  this->0x19A = 0;  this->0x196 = 0      (dwords, unaligned; in this store order)
// this->0x00 = 0x00653FA8             (vtable of ZHM2CameraClass)
// All stores come AFTER the base constructor call. EAX = this (`mov eax,esi`); the callee result does not reach EAX.
// Verified in the function lab (tests/lab/ZHM2CameraClass_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHM2CameraClass_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042FED0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x192, 0u);
    wr<uint32_t>(self, 0x19A, 0u);
    wr<uint32_t>(self, 0x196, 0u);
    wr<uint32_t>(self, 0x00, 0x00653FA8u);
    return self;
}

} // namespace h2::impl
