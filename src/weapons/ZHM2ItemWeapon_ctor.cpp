// ZHM2ItemWeapon constructor -- 0x00503EA0 -- ZItemWeapon base constructor, the HM2ItemWeapon vtable, four zeroed fields and the init call 0x00503FC0.
//
//   ZHM2ItemWeapon* __thiscall ZHM2ItemWeapon_ctor(ZHM2ItemWeapon* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x004759D0, this, a1, a2, a3);                      // base constructor (RET 12, result ignored)
//   [0x00] = 0x00656E68;  [0xF5] = 0;  [0x101] = 0;  [0xFD] = 0;  [0xF9] = 0;     // unaligned dword stores, all BEFORE the call below
//   callThis(0x00503FC0, this);                                  // RET (no args), result ignored
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret, no jump into the tail). Callee-EAX: no callee result reaches EAX.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZHM2ItemWeapon_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2ItemWeapon_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004759D0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00656E68u);
    h2::wr<uint32_t>(self, 0xF5, 0u);
    h2::wr<uint32_t>(self, 0x101, 0u);
    h2::wr<uint32_t>(self, 0xFD, 0u);
    h2::wr<uint32_t>(self, 0xF9, 0u);
    h2::callThis<uint32_t>(0x00503FC0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
