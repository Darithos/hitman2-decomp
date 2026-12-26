// ZDrawBaseGeoms::GetDrawEntry -- 0x00618C80 -- (renderbase.cpp) address of the 0x3C-byte draw entry that belongs to a geometry: this + 0x1FF8 + 0x3C * (geom->0x5A & 0x7FFF).
//
//   void* __thiscall ZDrawBaseGeoms_GetDrawEntry(void* this, const void* geom);     // RET 4; EAX = the entry address (all of EAX is written by the final `lea`)
//
//   idx = (uint16_t)geom[0x5A] ; [esp+4] = idx (the original overwrites its own stack argument slot: not observable) ; jmp 0x00618CA0 (skips 0x13 bytes of NOP padding) ;
//   return this + 0x1FF8 + 0x3C * (idx & 0x7FFF) ;
// The queue size 54 covers the whole range 0x00618C80..0x00618CB5 including that NOP padding between the `jmp` and its target (it is not code).
// Verified in the function lab (tests/lab/ZDrawBaseGeoms_GetDrawEntry.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZDrawBaseGeoms_GetDrawEntry(void* self, void* /*edx*/, void* geom) {
    const uint32_t idx = h2::rd<uint16_t>(geom, 0x5A);
    return (idx & 0x7FFFu) * 0x3Cu + static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x1FF8u;
}

} // namespace h2::impl
