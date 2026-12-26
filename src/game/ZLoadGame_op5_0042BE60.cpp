// ZLoadGame::operator>>(__int64&) -- 0x0042BE60 -- read 8 bytes into the destination through virtual slot 6 of the load object, return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042BE60(ZLoadGame* this, void* dst);                // RET 4, returns this
//
// vcall(this, slot 6, dst, 8);  return this. Verified in the function lab (tests/lab/ZLoadGame_op5_0042BE60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5_0042BE60(void* self, void* /*edx*/, void* dst) {
    h2::vcall<void>(self, 6, dst, 8u);
    return self;
}

} // namespace h2::impl
