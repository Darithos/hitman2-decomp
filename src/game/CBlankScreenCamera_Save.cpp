// CBlankScreenCamera_Save -- 0x004E9BA0 -- (blankscreencamera.cpp; no direct caller, vtable slot) save the camera state: base Save first, then three dwords of this to the stream.
//
//   uint32_t __thiscall CBlankScreenCamera_Save(void* this, void* ar);     // RET 4; EAX = r0 when the base Save returns AL == 0, else (r3 & 0xFFFFFF00) | 1
//
//   r0 = 0x004C4D20(this, ar);                  // base Save, __thiscall, ONE stack argument (RET 4); its result is the original's EAX when AL == 0 (`test al,al ; jnz`)
//   if ((r0 & 0xFF) == 0) return r0;            // `pop edi ; pop esi ; ret 4` with EAX untouched
//   0x0042BDC0(ar, [this+0x8E]);                // operator<<(ZSaveGame*, int): __thiscall ECX = ar, ONE stack argument (RET 4); each field is read right before its call
//   0x0042BDC0(ar, [this+0x92]);
//   r3 = 0x0042BDC0(ar, [this+0x96]);
//   return (r3 & 0xFFFFFF00) | 1;               // `pop edi ; mov al,1 ; pop esi ; ret 4`: only AL is written
//
// Callee-EAX: 0x004C4D20 (56 bytes) writes all of EAX before its `mov al,1` (`xor eax,eax ; mov al,[esi+0x84]`; the result of 0x0042BE00 stays in bits 8..31), so a plain call carries its EAX;
// 0x0042BDC0 (23 bytes) ends in `mov eax,esi` (its ECX), all of EAX on its only path. The AL == 0 path cannot happen in the game (0x004C4D20 always ends with AL = 1) but the lab drives it.
// The unaligned fields +0x8E/+0x92/+0x96 are read as dwords like the original. PS2 twin: CBlankScreenCamera::Save (same shape).
// Verified in the function lab (tests/lab/CBlankScreenCamera_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CBlankScreenCamera_Save(void* self, void* /*edx*/, void* ar) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x004C4D20, self, ar);
    if ((r0 & 0xFFu) == 0u) return r0;
    h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x8E));
    h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x92));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x96));
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
