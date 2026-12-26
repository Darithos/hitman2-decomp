// FUN_00428dd0 -- 0x00428DD0 -- load loop: call vtable slot 5 of the stream object `obj` once per entry of an 8-byte-stride table with the ADDRESS of the entry's second dword
// (obj is a ZLoadGame: slot 5 = Get(uint*), `ret 4`; caller `Load` FUN_00426D62: `push esi ; mov ecx,edi ; call`).
//
//   uint32_t __thiscall FUN_00428dd0(void* this, void* obj);       // RET 4; EAX = [this+0x4c] re-read after the last call (all of EAX), 0 when the table is empty
//
//   n = [this+0x4c];  i = 0;
//   if (n != 0) do { obj->vf5( &((uint32_t*)[this+0x44])[i*2 + 1] );  n = [this+0x4c];  ++i; } while (i != n);    // the table pointer and the count are RE-READ every iteration
//   return n;
//
// Same as FUN_00428da0 but the argument is `lea edx,[ecx+esi*8+4]` (an address) and the slot is +0x14. EAX AT THE RET: the count reloaded after the call (`mov eax,[edi+0x4c]`), 0 on the empty path;
// the slot call's result is dead. The loop ends on `i == n`, as in the original.
// Verified in the function lab (tests/lab/FUN_00428dd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428dd0(void* self, void* /*edx*/, void* obj) {
    uint32_t n = h2::rd<uint32_t>(self, 0x4c);
    uint32_t i = 0;
    if (n != 0) {
        do {
            const uint32_t base = h2::rd<uint32_t>(self, 0x44);
            const uint32_t edx = base + i * 8u + 4u;
            h2::vcall<uint32_t>(obj, 5, edx);
            n = h2::rd<uint32_t>(self, 0x4c);
            ++i;
        } while (i != n);
    }
    return n;
}

} // namespace h2::impl
