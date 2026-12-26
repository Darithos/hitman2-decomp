// ZSaveGame::operator<<(__int64) -- 0x0042BE40 -- write the 8-byte value through virtual slot 4 of the save object, return the object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042BE40(ZSaveGame* this, int64_t value);            // RET 8, returns this
//
// vcall(this, slot 4, &value, 8);  return this. Verified in the function lab (tests/lab/ZSaveGame_op6_0042BE40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042BE40(void* self, void* /*edx*/, uint32_t lo, uint32_t hi) {
    uint32_t v[2] = {lo, hi};
    h2::vcall<void>(self, 4, &v[0], 8u);
    return self;
}

} // namespace h2::impl
