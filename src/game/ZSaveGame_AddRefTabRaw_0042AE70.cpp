// ZSaveGame::AddRefTabRaw(REFTAB*) (virtual) -- 0x0042AE70 -- write a reference table: two header values, then every entry with a size.
//
//   uint32_t __thiscall ZSaveGame_AddRefTabRaw_0042AE70(ZSaveGame* this, REFTAB* tab);   // RET 4; returns 0 (the end of the enumeration)
//
// a = vcall(tab, slot 5);  vcall(this, slot 3, a);  b = vcall(tab, slot 6);  vcall(this, slot 3, b);
// vcall(tab, slot 18, &cookie);  item = vcall(tab, slot 21, &cookie);
// while (item != 0) { vcall(this, slot 4, item, b * 4);  item = vcall(tab, slot 21, &cookie); }
// `cookie` is a 12-byte local of the original (only its address is passed). Verified in the function lab (tests/lab/ZSaveGame_AddRefTabRaw_0042AE70.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_AddRefTabRaw_0042AE70(void* self, void* /*edx*/, void* tab) {
    uint32_t cookie[3];
    const uint32_t a = h2::vcall<uint32_t>(tab, 5);
    h2::vcall<void>(self, 3, a);
    const uint32_t b = h2::vcall<uint32_t>(tab, 6);
    h2::vcall<void>(self, 3, b);
    h2::vcall<void>(tab, 18, &cookie[0]);
    uint32_t item = h2::vcall<uint32_t>(tab, 21, &cookie[0]);
    while (item != 0) {
        h2::vcall<void>(self, 4, item, b << 2);
        item = h2::vcall<uint32_t>(tab, 21, &cookie[0]);
    }
    return item;
}

} // namespace h2::impl
