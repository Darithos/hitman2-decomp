// ZLNKWHANDS vtable slot 287 -- 0x00481B60 -- forward five arguments to the sub-object at +0x378 (0x0046FF80), passing `this` as the first one.
//
//   uint32_t __thiscall ZLNKWHANDS_vf287(ZLNKWHANDS* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = the 0x0046FF80 result
//
// Same as ZLNKWHANDS_vf286 with the sub-object at +0x378 instead of +0x310. The original copies a2..a5 into a 16-byte stack block (sub esp,0x10), pushes a1 and `this`, and calls 0x0046FF80 with
// ECX = this + 0x378; the block sits directly above the two pushes, so the callee (RET 0x18) sees SIX stack dwords: (this, a1, a2, a3, a4, a5).
//   return callThis(0x0046FF80, this + 0x378, this, a1, a2, a3, a4, a5)
//
// EAX AT THE RET (callee-EAX rule): EAX = the 0x0046FF80 result. Its exits are the results of 0x0046FE40 (RET 4), 0x0046FE30 (`mov eax,[ecx+0x35] ; setl al`) or 0x0046FBC0 (RET 8), and each of
// those writes EAX in full before anything depends on the entry EAX (0x0046FE40 begins with a call that sets EAX; 0x0046FBC0 begins with `mov eax,[esp+0xC]` after its first call), so
// 0x0046FF80 never returns its entry EAX and a plain callThis result is exact.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf287.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf287(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    return h2::callThis<uint32_t>(0x0046FF80, static_cast<uint8_t*>(self) + 0x378,
                                  static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1, a2, a3, a4, a5);
}

} // namespace h2::impl
