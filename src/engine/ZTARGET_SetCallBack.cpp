// ZTARGET_SetCallBack -- 0x0046FC90 -- (callers 0x0046FEE5, 0x0047129E, 0x0047131E, 0x0046FF63, 0x0046FFB0, 0x004800E5, 0x00481C30, 0x0048455A: `mov ecx,esi ; push x4 ; call`) store the
// four argument dwords at this+0x3D .. this+0x4C (a callback record).
//
//   uint32_t __thiscall ZTARGET_SetCallBack(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0x10; EAX = a2
//
//   [this+0x3D] = a0; [this+0x41] = a1; [this+0x45] = a2; [this+0x49] = a3;     // raw dword stores at odd offsets, in the order a0, a1, a2, a3
//   return a2;                                                                     // the last write to EAX is `mov eax,[esp+0xC]` (the third argument); EDX ends as a3
//
// Verified in the function lab (tests/lab/ZTARGET_SetCallBack.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTARGET_SetCallBack(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0x3D, a0);
    h2::wr<uint32_t>(self, 0x41, a1);
    h2::wr<uint32_t>(self, 0x45, a2);
    h2::wr<uint32_t>(self, 0x49, a3);
    return a2;
}

} // namespace h2::impl
