// ZCloth vtable slot 55 -- 0x00436E20 -- forward to the cloth draw routine 0x00436E40 with a fifth argument 0.
//
//   uint32_t __thiscall ZCloth_vf055(ZCloth* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);        // RET 0x10; EAX = the result of 0x00436E40
//
// return 0x00436E40(this, a1, a2, a3, a4, 0)          (__thiscall, RET 0x14; pushed 0, a4, a3, a2, a1; the result of this LAST call stays in EAX)
//
// EAX of the callee (read in its asm, 5 `ret 0x14` sites): it ends in a virtual call (slot 93 of the object a1) whose result stays in EAX, or in `mov eax,[esi+0x84]`
// / a zero tested from [esi+0x8C] / [esi+0x84]. EAX is always written inside 0x00436E40 (before each vcall it holds a value loaded there, never the caller's), so the
// callee's result does not depend on the EAX at its entry and a plain call is exact: no preload thunk needed.
// Verified in the function lab (tests/lab/ZCloth_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCloth_vf055(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x00436E40, self, a1, a2, a3, a4, 0u);
}

} // namespace h2::impl
