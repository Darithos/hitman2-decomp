// CCutSequenceSound_Load -- 0x004944E0 -- save-game load of a cut-sequence sound event (vtable slot 3 at 0x0064C1B4): load the base event, then read the sound id dword into this+0x108.
//
//   uint32_t __thiscall CCutSequenceSound_Load(void* this, void* stream);   // RET 4; EAX = the base Load's EAX when it reports failure, else (stream-call EAX & 0xFFFFFF00) | 1
//
//   r = 0x00493F70(this, stream);                          // CCutSequenceEvent::Load: __thiscall, one stack argument, RET 4 (always ends `mov al,1` in the real game)
//   if (AL(r) == 0) return r;                              // `test al,al ; jnz` : the early `ret 4` returns the callee's EAX untouched, in full
//   s = 0x0042BDE0(stream, this + 0x108);                  // ZLoadGame::operator>>(uint32*): __thiscall on the STREAM, one stack argument, RET 4; returns ECX (`mov eax,esi`)
//   return (s & 0xFFFFFF00u) | 1u;                         // `mov al,1` after the call: only AL is written, bits 8..31 are the stream call's EAX
//
// Callee-EAX: 0x00493F70 and 0x0042BDE0 both write all of EAX before their final `mov al,1` / `ret` (0x0042BDE0 ends `mov eax,esi`; 0x00493F70's last write to EAX is the result
// of 0x0042BDE0), so neither depends on the EAX it is entered with and plain calls are exact. The failure path cannot occur with the real callee (AL is always 1) but is reproduced
// anyway. Verified in the function lab (tests/lab/CCutSequenceSound_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSound_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x00493F70, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t s = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x108);
    return (s & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
