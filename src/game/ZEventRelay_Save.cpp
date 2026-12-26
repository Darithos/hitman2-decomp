// ZEventRelay::Save -- 0x004D4EB0 -- write the event relay state to a save stream (hm2events.cpp).
//
//   uint32_t __thiscall ZEventRelay_Save(ZEventRelay* this, ZSaveGame* save);   // RET 4; AL = 1, bits 8..31 = result of the last call
//
//   this+8 &= ~0x40;                                                  (in place: `and dword ptr [esi+8],0xffffffbf`)
//   0x0042BD80(save, (uint32_t)*(uint16_t*)(this+0x72))      write a word value (zero-extended), __thiscall, RET 4
//   0x0042BD80(save, (uint32_t)*(uint16_t*)(this+0x74))
//   0x0042BDC0(save, *(uint32_t*)(this+0x78))                write a dword value
//   0x0042BE00(save, (uint32_t)*(uint8_t*)(this+0x7C))       write a byte value (zero-extended)
//   return true;
//
// EAX AT THE RET: the original ends `mov al,1` after the 0x0042BE00 call: only AL is written, bits 8..31 = the EAX of that call. The three callees are direct and every
// path ends `mov eax,esi` (return their `this`, read from their asm), so no preload thunk is needed; the result is returned as (r & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/ZEventRelay_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZEventRelay_Save(void* self, void* /*edx*/, void* save) {
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, save, static_cast<uint32_t>(rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, save, static_cast<uint32_t>(rd<uint16_t>(self, 0x74)));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x78));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, save, static_cast<uint32_t>(rd<uint8_t>(self, 0x7C)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
