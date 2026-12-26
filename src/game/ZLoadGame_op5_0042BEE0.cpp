// ZLoadGame::operator>>(float[9]&) -- 0x0042BEE0 -- read 36 bytes into the destination through virtual slot 6 of the load object, return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042BEE0(ZLoadGame* this, void* dst);                // RET 4, returns this
//
// vcall(this, slot 6, dst, 36);  return this. Verified in the function lab (tests/lab/ZLoadGame_op5_0042BEE0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5_0042BEE0(void* self, void* /*edx*/, void* dst) {
    h2::vcall<void>(self, 6, dst, 36u);
    return self;
}

} // namespace h2::impl
