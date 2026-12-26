// ZCloth vtable slot 82 -- 0x00435F10 -- call the 1057-byte method 0x00435F20 with the argument 1 (`push 1; call 0x00435F20; ret`).
//
//   uint32_t __thiscall ZCloth_vf082(ZCloth* this);          // plain RET; EAX = the result of 0x00435F20
//
//   return 0x00435F20(this /*ECX*/, 1);                       // __thiscall, 1 stack arg (RET 4); ECX is passed through unchanged
//
// Callee-EAX: 0x00435F20 starts with `mov eax,fs:[0]` (it never depends on the entry EAX) and its single `ret 4` returns what the last call inside it (0x005ADE90, a list clear that
// can pass EAX through) left in EAX - all inside the callee, so a plain call returns exactly what the original returns. The callee is mocked in the lab (SEH frame, 1 KB).
// No globals. Verified in the function lab (tests/lab/ZCloth_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCloth_vf082(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00435F20, self, 1u);
}

} // namespace h2::impl
