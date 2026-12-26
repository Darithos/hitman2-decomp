// ZMoveOnSpline::vf172 -- 0x005929E0 -- forward three values to the sub-object at this->0x5C (0x00597760), then store the fourth at this->0xC4.
//
//   uint32_t __thiscall ZMoveOnSpline_vf172(ZMoveOnSpline* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 16
//   EAX = a4 (the original ends with `mov eax,[esp+0x14]; mov [esi+0xC4],eax`, EAX is NOT touched afterwards: it returns its 4th argument).
//
// callThis(0x00597760, *(this+0x5C), a1, a2, a3)     (__thiscall, RET 12 = 3 dwords; ECX = this->0x5C read once, before the call; the result is ignored)
// *(this+0xC4) = a4;
// return a4;
//
// The four arguments are raw 32-bit stack dwords (they are floats for 0x00597760 but the original never touches them with the FPU, it only moves them: they are passed
// through bit for bit, so NaN patterns survive).
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf172.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf172(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::callThis<void>(0x00597760, rdp(self, 0x5C), a1, a2, a3);
    wr<uint32_t>(self, 0xC4, a4);
    return a4;
}

} // namespace h2::impl
