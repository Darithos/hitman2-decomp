// FUN_00428da0 -- 0x00428DA0 -- save loop: call vtable slot 3 of the stream object `obj` once per entry of an 8-byte-stride table with the entry's second dword
// (obj is a ZSaveGame: slot 3 = Add(uint), `ret 4`; caller FUN_00425D60 0x00425D78: `push esi ; mov ecx,ebx ; call`).
//
//   uint32_t __thiscall FUN_00428da0(void* this, void* obj);       // RET 4; EAX = [this+0x4c] re-read after the last call (all of EAX), 0 when the table is empty
//
//   n = [this+0x4c];  i = 0;
//   if (n != 0) do { obj->vf3( ((uint32_t*)[this+0x44])[i*2 + 1] );  n = [this+0x4c];  ++i; } while (i != n);      // the table pointer and the count are RE-READ every iteration
//   return n;
//
// EAX AT THE RET: `mov eax,[edi+0x4c]` after every call and `cmp esi,eax ; jnz` decide the loop, so EAX is the count (0 on the empty path: the `test eax,eax ; jz` leaves the loaded 0).
// The slot call's result is overwritten by that reload (dead). The loop ends on `i == n` (not `i >= n`), as in the original: a count that shrinks below i would run on.
// Verified in the function lab (tests/lab/FUN_00428da0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428da0(void* self, void* /*edx*/, void* obj) {
    uint32_t n = h2::rd<uint32_t>(self, 0x4c);
    uint32_t i = 0;
    if (n != 0) {
        do {
            const uint32_t v = h2::rd<uint32_t>(h2::rdp(self, 0x44), i * 8u + 4u);
            h2::vcall<uint32_t>(obj, 3, v);
            n = h2::rd<uint32_t>(self, 0x4c);
            ++i;
        } while (i != n);
    }
    return n;
}

} // namespace h2::impl
