// LINKSORTTIMEPRIOREFTAB::GetSort -- 0x005AFBA0 -- (data ref 0x0065F1AC: slot 33 of the vtable at 0x0065F128) the address of the sort-key field of a table element: pRef + EleSize*4 - 0x10.
//
//   void* __thiscall LINKSORTTIMEPRIOREFTAB_GetSort(void* this, void* pRef);       // RET 4; EAX = pRef + [this+0x18]*4 - 0x10 (an address, all of EAX; no memory access besides [this+0x18])
//
//   n = [this+0x18];  return pRef + n*4 - 0x10;       // lea eax,[ecx+eax*4-0x10] with ecx = pRef; wraps modulo 2^32 like the lea
//
// Vtable-only function (no direct caller): the convention is read from the asm (ECX = this read as a base, one stack argument, RET 4, EAX written by the `lea` on the only path).
// Verified in the function lab (tests/lab/LINKSORTTIMEPRIOREFTAB_GetSort.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall LINKSORTTIMEPRIOREFTAB_GetSort(void* self, void* /*edx*/, uint32_t pRef) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x18);
    return pRef + n * 4u - 0x10u;
}

} // namespace h2::impl
