// CActionController_Save -- 0x00488D20 -- save the CActionController: clear flag bit 6 of this->0x08, then stream the dword at this+0x76 into the save stream through 0x004885C0.
// Referenced only from the vtable slot at 0x0064B6B8 (no direct caller).
//
//   uint32_t __thiscall CActionController_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x004885C0 (see below)
//
//   [this+8] &= 0xFFFFFFBF;                                   // `and dword ptr [ecx+8],0xffffffbf`, one read-modify-write
//   r = 0x004885C0(this + 0x76, stream);                      // __thiscall (ECX = this+0x76), one stack argument, RET 4 (FUN_004885c0: stream << [this+0x76])
//   return (r & 0xFFFFFF00) | 1;                              // `mov al,1`: only AL is written after the call, bits 8..31 are the callee's EAX
//
// Callee-EAX: 0x004885C0 writes all of EAX on its single path (`mov eax,[ecx]` first, then it returns the result of 0x0042BDC0, which ends `mov eax,esi` = the stream pointer), so a plain
// call is enough here (no preload thunk): the bits 8..31 of the result are the stream pointer's.
// Verified in the function lab (tests/lab/CActionController_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CActionController_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x004885C0, static_cast<uint8_t*>(self) + 0x76, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
