// ZLoadGame::GetRefTabRaw(LINKSORTREFTAB*) -- 0x0042BBD0 -- read a counted table of (int, int) pairs from the load stream into a ref-tab object.
//
//   uint32_t __thiscall ZLoadGame_GetRefTabRaw(ZLoadGame* this, LINKSORTREFTAB* tab);   // RET 4
//
// EAX = the table count: the original re-reads its argument slot (which it passed by address to this->vf5 as the "count" output) after
//       every iteration for the loop test, and EAX at the RET is that last read (0 on the empty path). It is not void.
//
// 1. tab->vf3()                          (virtual slot 3 = +0x0C, no stack args; result ignored)
// 2. this->vf5(&count)                   (virtual slot 5 = +0x14; writes the count into the ARGUMENT SLOT of the original: [esp+0x18])
// 3. for (i = 0; i != count; )           (count re-read from memory after each iteration; skipped when count == 0)
//        0x0042BDE0(this, &B)            (__thiscall, RET 4: "read 4 bytes" -> B)   first call
//        0x0042BDE0(this, &A)            second call, A is the local BELOW B
//        tab->vf32(B, A, 0)              (virtual slot 32 = +0x80; the vtable of tab is re-read each time)
//        ++i
//
// Frame of the original (S = entry ESP, the return address): A = S-8, B = S-4, count slot = S+4. A callee that writes through &A may touch
// A and B (8 bytes of room), through &B only B. The local array reproduces that layout (loc[3] stands in for the return address).
// Verified in the function lab (tests/lab/ZLoadGame_GetRefTabRaw.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_GetRefTabRaw(void* self, void* /*edx*/, void* tab) {
    uint32_t loc[4];                           // [0] = A (S-8), [1] = B (S-4), [2] = placeholder for the return address (S), [3] = count (S+4)
    loc[2] = 0;
    h2::vcall<uint32_t>(tab, 3);
    h2::vcall<uint32_t>(self, 5, &loc[3]);
    uint32_t eax = loc[3];
    uint32_t i = 0;
    if (eax != 0) {
        do {
            h2::callThis<uint32_t>(0x0042BDE0, self, &loc[1]);
            h2::callThis<uint32_t>(0x0042BDE0, self, &loc[0]);
            const uint32_t a = loc[0];
            const uint32_t b = loc[1];
            h2::vcall<uint32_t>(tab, 32, b, a, 0u);
            eax = loc[3];
            ++i;
        } while (i != eax);
    }
    return eax;
}

} // namespace h2::impl
