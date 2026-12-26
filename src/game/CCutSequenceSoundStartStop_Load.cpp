// CCutSequenceSoundStartStop_Load -- 0x00495240 -- CCutSequenceSoundStartStop::Load(ZLoadGame&) (cutsequence.cpp): load the base event (CCutSequenceEvent::Load = 0x00493F70), then read eleven
// fields of this sequence from the save stream with the stream's operator>> (0x0042BDE0, one pointer argument each).
//
//   uint32_t __thiscall CCutSequenceSoundStartStop_Load(void* this, void* stream);      // RET 4; EAX = see below (a bool in AL on the first exit)
//
//   r = 0x00493F70(this, stream);  if (AL(r) == 0) return r;                              // `call ; test al,al ; jnz` ; EAX = the callee's whole EAX
//   for off in {0x7A, 0x82, 0x86, 0x92, 0x96, 0xB7, 0x8A, 0x8E, 0x9A, 0x9E, 0xA6}:        // eleven calls, stream.operator>>(this + off), in exactly this order
//       last = 0x0042BDE0(stream, this + off);                                            // __thiscall on the stream, RET 4; returns the stream (ESI) in all of EAX
//   return (last & 0xFFFFFF00) | 1;                                                      // `mov al,1` after the last call: the upper 24 bits are the last callee's EAX
//
// Callees (RET n read from their asm): 0x00493F70 RET 4 (ends `mov al,1` after calls that leave the stream in EAX, so its AL is always 1 and the first exit is only reachable with a mock;
// still kept), 0x0042BDE0 RET 4 (`mov eax,esi`). PS2 twin (CCutSequenceSoundStartStop::Load, high) reads the same eleven fields. The callee-EAX rule needs no preload thunk: 0x00493F70
// and 0x0042BDE0 each write all of EAX before their `ret` whatever EAX they were entered with.
// Verified in the function lab (tests/lab/CCutSequenceSoundStartStop_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundStartStop_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x00493F70, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    static const uint32_t kOffsets[11] = {0x7A, 0x82, 0x86, 0x92, 0x96, 0xB7, 0x8A, 0x8E, 0x9A, 0x9E, 0xA6};
    uint32_t last = 0;
    for (unsigned i = 0; i < 11; ++i)
        last = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + kOffsets[i]);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
