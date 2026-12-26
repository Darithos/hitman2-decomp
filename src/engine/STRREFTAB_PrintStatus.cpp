// STRREFTAB_PrintStatus -- 0x005AFFE0 -- reftab.cpp: walk a table's own iterator to its end (the method is a debug print in the original source; nothing is printed in the retail build,
// only the iteration is left): begin the iteration, then step it until the step reports "no more".
//
//   uint32_t __thiscall STRREFTAB_PrintStatus(void* this);   // plain RET, no stack argument; EAX = 0 when this != 0, the CALLER's EAX when this == 0
//
//   if (this == 0) return entryEax;
//   uint32_t it[3];                          // the original reserves 12 bytes (`sub esp,0xC`): the callees may write all of them
//   this->vf18(it);                          // `call [eax+0x48]`: begin (out = the 12-byte local)          (vtable read from [this])
//   this->vf20(it);                          // `call [edx+0x50]`: step  (out = the local)
//   while (it[0] != 0) this->vf20(it);       // `mov eax,[esp+4] ; test eax,eax ; jnz`
//   return 0;                                // every non-null path leaves EAX = it[0] = 0 (the loop and the early exit both leave through `test eax,eax ; jz`)
//
// Slots 18 (0x48/4) and 20 (0x50/4) of the vtable stored in [this]: the receiver class is not a single known class (this is the base-table method), slot = (address read - vtable base) / 4
// with the base being whatever vtable the object holds. The results of both calls are discarded (EAX is reloaded from it[0] before every test), so plain vcalls are right.
// Alignment filler: the original has `lea ebx,[ebx]` (6 bytes) at 0x005B000A before the loop label, executed on the fall-through: pad 005AFFE0@005B000A (6 bytes, executed).
// Verified in the function lab (tests/lab/STRREFTAB_PrintStatus.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall STRREFTAB_PrintStatus(void* self, uint32_t entryEax) {
    if (!self) return entryEax;
    volatile uint32_t it[3];
    h2::vcall<uint32_t>(self, 0x48 / 4, const_cast<uint32_t*>(it));
    h2::vcall<uint32_t>(self, 0x50 / 4, const_cast<uint32_t*>(it));
    while (it[0] != 0) h2::vcall<uint32_t>(self, 0x50 / 4, const_cast<uint32_t*>(it));
    return 0u;
}

} // namespace h2::impl
