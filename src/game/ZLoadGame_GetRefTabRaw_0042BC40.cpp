// ZLoadGame::GetRefTabRaw(LINKSORTTIMEPRIOREFTAB*) -- 0x0042BC40 -- read a counted table of (int, int, int) triples from the load stream into a ref-tab object.
//
//   uint32_t __thiscall ZLoadGame_GetRefTabRaw_0042BC40(ZLoadGame* this, LINKSORTTIMEPRIOREFTAB* tab);   // RET 4
//
// EAX = the table count: the original re-reads its argument slot (which it passed by address to this->vf5 as the "count" output) after
//       every iteration for the loop test, and EAX at the RET is that last read (0 on the empty path). It is not void.
//
// 1. tab->vf3()                          (virtual slot 3 = +0x0C, no stack args; result ignored)
// 2. this->vf5(&count)                   (virtual slot 5 = +0x14; writes the count into the ARGUMENT SLOT of the original: [esp+0x1C])
// 3. for (i = 0; i != count; )           (count re-read from memory after each iteration; skipped when count == 0)
//        0x0042BDE0(this, &C)            (__thiscall, RET 4: "read 4 bytes")   FIRST into C (the highest local), then
//        0x0042BDE0(this, &A)            into A (the lowest local), then
//        0x0042BDE0(this, &B)            into B
//        tab->vf32(C, B, A)              (virtual slot 32 = +0x80; the vtable of tab is read after A and B were loaded; C is loaded last)
//        ++i
//
// Frame of the original (S = entry ESP, the return address): A = S-12, B = S-8, C = S-4, count slot = S+4. A callee that writes through &A may touch
// A, B and C (12 bytes of room), through &B B and C, through &C only C. The local array reproduces that layout (loc[3] stands in for the return address).
// Verified in the function lab (tests/lab/ZLoadGame_GetRefTabRaw_0042BC40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_GetRefTabRaw_0042BC40(void* self, void* /*edx*/, void* tab) {
    uint32_t loc[5];                           // [0] = A (S-12), [1] = B (S-8), [2] = C (S-4), [3] = placeholder for the return address (S), [4] = count (S+4)
    loc[3] = 0;
    h2::vcall<uint32_t>(tab, 3);
    h2::vcall<uint32_t>(self, 5, &loc[4]);
    uint32_t eax = loc[4];
    uint32_t i = 0;
    if (eax != 0) {
        do {
            h2::callThis<uint32_t>(0x0042BDE0, self, &loc[2]);
            h2::callThis<uint32_t>(0x0042BDE0, self, &loc[0]);
            h2::callThis<uint32_t>(0x0042BDE0, self, &loc[1]);
            const uint32_t a = loc[0];
            const uint32_t b = loc[1];
            const uint32_t c = loc[2];
            h2::vcall<uint32_t>(tab, 32, c, b, a);
            eax = loc[4];
            ++i;
        } while (i != eax);
    }
    return eax;
}

} // namespace h2::impl
