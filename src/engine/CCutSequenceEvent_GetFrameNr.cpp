// CCutSequenceEvent_GetFrameNr -- 0x00494A50 -- getter: the frame number of the event, the dword at this+0x72. Vtable slot 33 of the CCutSequenceEvent family (nine vtables point at it).
//
//   uint32_t __thiscall CCutSequenceEvent_GetFrameNr(void* this);     // plain RET, no stack argument; EAX = [this+0x72] in full (`mov eax,[ecx+0x72]`)
//
// No direct caller (vtable slots only; CCutSequenceList::FrameUpdate calls it through a loaded pointer), so the convention is the asm's: ECX = this, plain RET.
// Verified in the function lab (tests/lab/CCutSequenceEvent_GetFrameNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceEvent_GetFrameNr(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x72);
}

} // namespace h2::impl
