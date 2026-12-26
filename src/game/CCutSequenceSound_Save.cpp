// CCutSequenceSound_Save -- 0x004944B0 -- save-game save of a cut-sequence sound event (vtable slot 2 at 0x0064C1B0): save the base event, then write the sound id dword from this+0x108.
//
//   uint32_t __thiscall CCutSequenceSound_Save(void* this, void* stream);   // RET 4; EAX = the base Save's EAX when it reports failure, else (stream-call EAX & 0xFFFFFF00) | 1
//
//   r = 0x004FF520(this, stream);                          // CCutSequenceEvent::Save: __thiscall, one stack argument, RET 4 (always ends `mov al,1` in the real game)
//   if (AL(r) == 0) return r;                              // `test al,al ; jnz` : the early `ret 4` returns the callee's EAX untouched, in full
//   v = [this+0x108];                                      // read AFTER the first call
//   s = 0x0042BDC0(stream, v);                             // ZSaveGame::operator<<(uint32): __thiscall on the STREAM, one stack argument (the value), RET 4; returns ECX (`mov eax,esi`)
//   return (s & 0xFFFFFF00u) | 1u;                         // `mov al,1` after the call: only AL is written, bits 8..31 are the stream call's EAX
//
// Callee-EAX: 0x004FF520 ends `mov al,1` after calling 0x0042BDC0 (which ends `mov eax,esi`), 0x0042BDC0 writes all of EAX: neither depends on the EAX it is entered with, plain calls
// are exact. The failure path cannot occur with the real callee (AL is always 1) but is reproduced anyway. Verified in the function lab (tests/lab/CCutSequenceSound_Save.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSound_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004FF520, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t v = h2::rd<uint32_t>(self, 0x108);
    const uint32_t s = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (s & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
