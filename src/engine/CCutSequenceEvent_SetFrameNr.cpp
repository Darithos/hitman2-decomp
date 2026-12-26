// CCutSequenceEvent_SetFrameNr -- 0x00494A60 -- setter: store the argument as the frame number of the event, the dword at this+0x72. Vtable slot 34 of the CCutSequenceEvent family.
//
//   uint32_t __thiscall CCutSequenceEvent_SetFrameNr(void* this, uint32_t frame);     // RET 4; EAX = the argument (`mov eax,[esp+4]` is the value stored)
//
//   [this+0x72] = frame;  return frame;
//
// No direct caller (vtable slots only): the convention is the asm's (ECX = this, one stack argument, RET 4).
// Verified in the function lab (tests/lab/CCutSequenceEvent_SetFrameNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceEvent_SetFrameNr(void* self, void* /*edx*/, uint32_t frame) {
    h2::wr<uint32_t>(self, 0x72, frame);
    return frame;
}

} // namespace h2::impl
