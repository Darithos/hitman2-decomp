// CCutSequenceSoundStartStop_Save -- 0x00495300 -- CCutSequenceSoundStartStop::Save(ZSaveGame&) (cutsequence.cpp): save the base event (0x004FF520), then write the same eleven fields as
// CCutSequenceSoundStartStop_Load reads, each as a dword VALUE through the stream's operator<< (0x0042BDC0, one stack argument).
//
//   uint32_t __thiscall CCutSequenceSoundStartStop_Save(void* this, void* stream);      // RET 4; EAX = see below (a bool in AL on the first exit)
//
//   r = 0x004FF520(this, stream);  if (AL(r) == 0) return r;                              // `call ; test al,al ; jnz` ; EAX = the callee's whole EAX
//   for off in {0x7A, 0x82, 0x86, 0x92, 0x96, 0xB7, 0x8A, 0x8E, 0x9A, 0x9E, 0xA6}:        // eleven calls, the dword at this+off is loaded right before its call
//       last = 0x0042BDC0(stream, [this + off]);                                          // __thiscall on the stream, RET 4; returns the stream (ESI) in all of EAX
//   return (last & 0xFFFFFF00) | 1;                                                      // `mov al,1` after the last call
//
// Callees (RET n read from their asm): 0x004FF520 RET 4 (clears bit 6 of [this+8], saves the base: `mov al,1` at its end, so AL is always 1 and the first exit is only reachable with a
// mock; still kept), 0x0042BDC0 RET 4 (`mov eax,esi`). The first value goes through the slot reserved by the leading `push ecx` (the original stores [esi+0x7A] into it through EAX = ESP).
// PS2 twin (CCutSequenceSoundStartStop::Save, high) writes the same fields. The callee-EAX rule needs no preload thunk: both callees write all of EAX on every path whatever EAX they get.
// Verified in the function lab (tests/lab/CCutSequenceSoundStartStop_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundStartStop_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004FF520, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    static const uint32_t kOffsets[11] = {0x7A, 0x82, 0x86, 0x92, 0x96, 0xB7, 0x8A, 0x8E, 0x9A, 0x9E, 0xA6};
    uint32_t last = 0;
    for (unsigned i = 0; i < 11; ++i) {
        const uint32_t v = h2::rd<uint32_t>(self, kOffsets[i]);
        last = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    }
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
