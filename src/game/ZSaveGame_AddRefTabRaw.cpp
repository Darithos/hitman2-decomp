// ZSaveGame::AddRefTabRaw(LINKSORTREFTAB*) (virtual) -- 0x0042AF60 -- write a link-sort reference table: one header value, then (id, float) for every entry.
//
//   uint32_t __thiscall ZSaveGame_AddRefTabRaw(ZSaveGame* this, LINKSORTREFTAB* tab);   // RET 4; returns 0 (the last vf21 result, which ends the loop)
//
// a = tab.vf5();  this.vf3(a);  tab.vf18(&it);  e = tab.vf21(&it);
// while (e != 0) {
//     f = tab.vf33(e);                       // float result in ST0, stored as a float (FSTP) right after the call
//     this << *(uint32_t*)e;                 // 0x0042BDC0, __thiscall, RET 4: [e] is read after vf33 returns
//     this << bits(f);                       // the float's 32-bit pattern
//     e = tab.vf21(&it);
// }
// `it` is a 12-byte local of the original (sub esp,0xC), only its address is passed. EAX is the vf21 result that ended the loop: always 0.
// (The original also reuses its own argument slot [esp+0x1c] to hold the float between the calls; that slot belongs to the callee and is dead after RET 4.)
// Verified in the function lab (tests/lab/ZSaveGame_AddRefTabRaw.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_AddRefTabRaw(void* self, void* /*edx*/, void* tab) {
    uint32_t it[3];
    const uint32_t a = h2::vcall<uint32_t>(tab, 5);
    h2::vcall<void>(self, 3, a);
    h2::vcall<void>(tab, 18, &it[0]);
    void* e = h2::vcall<void*>(tab, 21, &it[0]);
    while (e != nullptr) {
        const float f = h2::vcall<float>(tab, 33, e);
        h2::callThis<void>(0x0042BDC0, self, h2::rd<uint32_t>(e, 0));
        uint32_t bits;
        std::memcpy(&bits, &f, sizeof bits);
        h2::callThis<void>(0x0042BDC0, self, bits);
        e = h2::vcall<void*>(tab, 21, &it[0]);
    }
    return 0u;
}

} // namespace h2::impl
