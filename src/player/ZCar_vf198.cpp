// ZCar vtable slot 198 -- 0x005904B0 -- per-frame car update: runs four steps on `this` and returns the last one's result.
//
//   uint32_t __thiscall ZCar_vf198(ZCar* this);                      // RET; EAX = the 0x00591260 result
//
// 0x005958D0(this);  0x00590F90(this);  0x005912F0(this);          -- __thiscall, no stack args (RET); results ignored
// return 0x00591260(this);                                          -- tail jump: __thiscall, no stack args, RET
//
// EAX: 0x00591260 builds its whole EAX before returning (`mov eax,[esp+4]; and eax,0x7FFFFFFF`, then `fnstsw ax`, then `mov al,x`: bits 16..31 from the float, AX from the live
// x87 status word, AL = 0/1) on every path, independent of its entry EAX, so a plain call returning its EAX is exact (EAX at the jump, the result of 0x005912F0, is dead).
// Verified in the function lab (tests/lab/ZCar_vf198.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCar_vf198(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005958D0, self);
    h2::callThis<uint32_t>(0x00590F90, self);
    h2::callThis<uint32_t>(0x005912F0, self);
    return h2::callThis<uint32_t>(0x00591260, self);
}

} // namespace h2::impl
