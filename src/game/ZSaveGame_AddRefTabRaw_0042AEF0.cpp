// ZSaveGame::AddRefTabRaw(LINKREFTAB*) (virtual) -- 0x0042AEF0 -- write a link reference table: one header value, then every link.
//
//   uint32_t __thiscall ZSaveGame_AddRefTabRaw_0042AEF0(ZSaveGame* this, LINKREFTAB* tab);   // RET 4; returns the last result of slot 20
//
// a = vcall(tab, slot 5);  vcall(this, slot 3, a);  vcall(tab, slot 18, &cookie);  r = vcall(tab, slot 20, &cookie);
// while (cookie != 0) { vcall(this, slot 3, r);  r = vcall(tab, slot 20, &cookie); }   return r.
// `cookie` is a local of the original (only its address is passed; slot 20 writes it). Verified in the function lab
// (tests/lab/ZSaveGame_AddRefTabRaw_0042AEF0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_AddRefTabRaw_0042AEF0(void* self, void* /*edx*/, void* tab) {
    uint32_t cookie[8];                                       // the original reserves 12 bytes (sub esp,0xC): slot 18 writes three dwords, so 2 overran the stack cookie

    const uint32_t a = h2::vcall<uint32_t>(tab, 5);
    h2::vcall<void>(self, 3, a);
    h2::vcall<void>(tab, 18, &cookie[0]);
    uint32_t r = h2::vcall<uint32_t>(tab, 20, &cookie[0]);
    while (cookie[0] != 0) {
        h2::vcall<void>(self, 3, r);
        r = h2::vcall<uint32_t>(tab, 20, &cookie[0]);
    }
    return r;
}

} // namespace h2::impl
