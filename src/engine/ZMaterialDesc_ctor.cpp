// ZMaterialDesc_ctor -- 0x00445760 -- constructor: run the base constructor 0x00455100 with the three arguments, store the ZMaterialDesc vtable 0x00643C80 and clear the object's fields
// (ten dwords), call the helper 0x00445940 on the object, then set the last two fields. EAX = this.
//
//   ZMaterialDesc* __thiscall ZMaterialDesc_ctor(ZMaterialDesc* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 0xC; EAX = this
//
// thiscall 0x00455100(this, a1, a2, a3);         // RET 12; the base constructor, result dead
// [this+0x00] = 0x00643C80;                      // vtable
// [this+0x18] = [this+0x1C] = [this+0x20] = [this+0x30] = [this+0x3C] = [this+0x34] = [this+0x38] = [this+0x24] = [this+0x40] = 0;      // in this order, before the next call
// thiscall 0x00445940(this);                     // RET 0, result dead (it may write fields of the object: the stores below come AFTER it)
// [this+0x28] = 0;  [this+0x2C] = 0x0A;
// return this;
// EAX at the RET = ESI = this (`mov eax,esi`); neither callee's EAX is used. The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is
// not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZMaterialDesc_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMaterialDesc_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00643C80u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x30, 0u);
    h2::wr<uint32_t>(self, 0x3C, 0u);
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x40, 0u);
    h2::callThis<uint32_t>(0x00445940, self);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x2C, 0x0Au);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
