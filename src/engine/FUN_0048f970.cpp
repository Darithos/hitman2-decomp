// FUN_0048f970 -- 0x0048F970 -- vtable method (slot at 0x0064BD24, no direct caller): compare the low word of the first argument with the words at this+0x7E and this+0x80 and call
// the matching virtual method of this (slot 33 for the first, slot 34 for the second). Always returns 0.
//
//   uint32_t __thiscall FUN_0048f970(void* this, uint32_t id, uint32_t /*unused*/);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX) on every path
//
//   if ((uint16_t)id == word [this+0x7E]) { this->vf033(); return 0; }       // `call [eax+0x84]`, ECX = this, no stack argument, result dead
//   if ((uint16_t)id == word [this+0x80]) this->vf034();                     // `call [edx+0x88]`, ECX = this, no stack argument, result dead (the vtable is re-read from this each time)
//   return 0;
//
// The second argument is not used (RET 8 pops it). The word compare reads only the low 16 bits of the first argument (`mov ax,[esp+4] ; cmp ax,[ecx+0x7e]`).
// Verified in the function lab (tests/lab/FUN_0048f970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048f970(void* self, void* /*edx*/, uint32_t id, uint32_t /*a2*/) {
    const uint16_t w = static_cast<uint16_t>(id);
    if (w == h2::rd<uint16_t>(self, 0x7E)) {
        h2::vcall<uint32_t>(self, 33);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x80)) h2::vcall<uint32_t>(self, 34);
    return 0u;
}

} // namespace h2::impl
