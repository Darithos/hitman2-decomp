// ZSaveGame::AddRefTabRaw(LINKSORTTIMEPRIOREFTAB*) (virtual) -- 0x0042AFE0 -- write a link-sort time/priority reference table: one header value, then 3 values per entry.
//
//   uint32_t __thiscall ZSaveGame_AddRefTabRaw_0042AFE0(ZSaveGame* this, LINKSORTTIMEPRIOREFTAB* tab);   // RET 4; returns 0 (the last vf21 result, which ends the loop)
//
// a = tab.vf5();  this.vf3(a);  tab.vf18(&it);  e = tab.vf21(&it);
// while (e != 0) {
//     r = tab.vf33(e);                       // returns a pointer to a 2-dword record
//     this << *(uint32_t*)e;                 // 0x0042BDC0, __thiscall, RET 4 -- each value is read right before its own call (after the previous call returned)
//     this << *(uint32_t*)(r + 4);
//     this << *(uint32_t*)(r + 0);
//     e = tab.vf21(&it);
// }
// `it` is a 12-byte local of the original (sub esp,0xC), only its address is passed. EAX is the vf21 result that ended the loop: always 0.
// Verified in the function lab (tests/lab/ZSaveGame_AddRefTabRaw_0042AFE0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_AddRefTabRaw_0042AFE0(void* self, void* /*edx*/, void* tab) {
    uint32_t it[3];
    const uint32_t a = h2::vcall<uint32_t>(tab, 5);
    h2::vcall<void>(self, 3, a);
    h2::vcall<void>(tab, 18, &it[0]);
    void* e = h2::vcall<void*>(tab, 21, &it[0]);
    while (e != nullptr) {
        const void* const r = h2::vcall<const void*>(tab, 33, e);
        h2::callThis<void>(0x0042BDC0, self, h2::rd<uint32_t>(e, 0));
        h2::callThis<void>(0x0042BDC0, self, h2::rd<uint32_t>(r, 4));
        h2::callThis<void>(0x0042BDC0, self, h2::rd<uint32_t>(r, 0));
        e = h2::vcall<void*>(tab, 21, &it[0]);
    }
    return 0u;
}

} // namespace h2::impl
