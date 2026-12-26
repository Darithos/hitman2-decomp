// FUN_004d60a0 -- 0x004D60A0 -- write a light object's state to a save stream (hm2lights.cpp; a Save method: clears flag 0x40 in this+8 first).
//
//   uint32_t __thiscall FUN_004d60a0(void* this, ZSaveGame* save);   // RET 4; AL = 1, bits 8..31 = result of the last call
//
//   this+8 &= ~0x40;                                                  (in place: `and dword ptr [esi+8],0xffffffbf`)
//   0x004D5E80(this, save)                                            __thiscall, one stack arg (the stream), RET 4; result dropped (EAX is overwritten by the next load)
//   0x0042BDC0(save, *(uint32_t*)(this+0x7B))                         write a dword value, __thiscall, RET 4
//   0x0042BE00(save, (uint32_t)*(uint8_t*)(this+0x83))                write a byte value (zero-extended)
//   0x0042BDC0(save, *(uint32_t*)(this+0x7F))                         the dword is read AFTER the previous call (`mov edx,[esi+0x7f]` follows it); the original stores it into a pushed slot
//   return true;
//
// EAX AT THE RET: the original ends `mov al,1` after the last 0x0042BDC0 call: only AL is written, bits 8..31 = the EAX of that call. 0x0042BDC0 and 0x0042BE00 are direct callees whose
// every path ends `mov eax,esi` (return their `this`, read from their asm), so no preload thunk is needed; returned as (r & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/FUN_004d60a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_004d60a0(void* self, void* /*edx*/, void* save) {
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004D5E80, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(save)));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x7B));
    h2::callThis<uint32_t>(0x0042BE00, save, static_cast<uint32_t>(rd<uint8_t>(self, 0x83)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x7F));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
