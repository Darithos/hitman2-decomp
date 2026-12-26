// CCutSequenceMove_LoadInit -- 0x00496FB0 -- read the data of a "move" cut-sequence event from the record cursor: a ref table into this+0x74, a dword into this+0x120 and a word into
// this+0x72. Vtable slot 38 of CCutSequenceMove (referenced only from the vtable entry at 0x0064C6FC); no direct caller.
//
//   uint32_t __thiscall CCutSequenceMove_LoadInit(void* this, void* cursor);   // RET 4; EAX = the result of the LAST read (0x005C1530), in full
//
//   0x005C10C0(cursor, this + 0x74);                      // DBREAD::GetRefTab(REFTAB&): __thiscall on the CURSOR (ECX = cursor), one stack argument, RET 4; result dead
//   v = 0x005C1430(cursor);                               // DBREAD -> uint32: __thiscall on the cursor, no stack argument, plain RET; EAX = the value (`mov eax,edx` on every path)
//   [this+0x120] = v;
//   w = 0x005C1530(cursor);                               // DBREAD -> uint16: same, ends `mov ax,dx` (bits 16..31 of EAX are what the callee computed itself, never the caller's EAX)
//   [this+0x72] = (uint16)w;
//   return w;                                             // EAX stays the callee's EAX
//
// Callee-EAX: 0x005C1430 and 0x005C1530 both start with `xor eax,eax ; mov al,[esi]` and write EAX before any return, so their EAX never depends on the EAX they are entered with;
// plain calls are exact (checked in their asm). Verified in the function lab (tests/lab/CCutSequenceMove_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceMove_LoadInit(void* self, void* /*edx*/, void* cursor) {
    h2::callThis<uint32_t>(0x005C10C0, cursor, static_cast<uint8_t*>(self) + 0x74);
    const uint32_t v = h2::callThis<uint32_t>(0x005C1430, cursor);
    h2::wr<uint32_t>(self, 0x120, v);
    const uint32_t w = h2::callThis<uint32_t>(0x005C1530, cursor);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(w));
    return w;
}

} // namespace h2::impl
