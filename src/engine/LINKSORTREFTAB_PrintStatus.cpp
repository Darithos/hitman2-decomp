// LINKSORTREFTAB::PrintStatus -- 0x005AF900 -- (data refs 0x0065F058 / 0x0065F0D0: slot 13 of the vtable at 0x0065F024 and slot 14 of the one at 0x0065F098) walk the whole table with its own
// iterator methods (a debugging dump whose loop body is empty in the release build): RunInitNxtRef(&it) then RunNxtRefPtr(&it) until it returns 0.
//
//   uint32_t __thiscall LINKSORTREFTAB_PrintStatus(void* this);       // plain RET, no stack argument; EAX = 0 (the walk ends on a zero result) or, for a null `this`, the CALLER'S EAX unchanged
//
//   if (this == 0) return;                             // `test esi,esi ; jz` : EAX never written -> entryEax
//   RefRun it;                                         // a 12-byte local (`sub esp,0xC`); both callees write up to 12 bytes through it (R2)
//   this->vf18(&it);                                   // call [vt+0x48]: one stack argument (targets 0x005AE2A0 / 0x005AF310 end in RET 4)
//   while (this->vf21(&it) != 0) {}                    // call [vt+0x54]: one stack argument (targets 0x005AE350 / 0x005AF350 end in RET 4, full EAX result); the vtable is RE-READ each call
//
// The loop leaves only when the whole EAX result of vf21 is 0 (`test eax,eax ; jz`), so EAX is exactly 0 on that path. Each vcall re-reads the vtable pointer from `this`. The convention is
// read from the asm (ECX = this, no stack argument, plain RET); vtable-only, no direct caller.
// Verified in the function lab (tests/lab/LINKSORTREFTAB_PrintStatus.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall LINKSORTREFTAB_PrintStatus(void* self, uint32_t entryEax) {
    if (!self) return entryEax;
    uint32_t it[3];                                   // the original's frame: `sub esp,0xC`
    h2::vcall<uint32_t>(self, 18, static_cast<void*>(it));
    while (h2::vcall<uint32_t>(self, 21, static_cast<void*>(it)) != 0u) {
    }
    return 0u;
}

} // namespace h2::impl
