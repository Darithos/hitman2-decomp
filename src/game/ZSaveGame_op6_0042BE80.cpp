// ZSaveGame::operator<<(float[3]&) -- 0x0042BE80 -- write the 12 bytes the argument refers to through virtual slot 4 of the save object, return the object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042BE80(ZSaveGame* this, const void* src);          // RET 4, returns this
//
// vcall(this, slot 4, src, 12);  return this. Verified in the function lab (tests/lab/ZSaveGame_op6_0042BE80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042BE80(void* self, void* /*edx*/, const void* src) {
    h2::vcall<void>(self, 4, src, 12u);
    return self;
}

} // namespace h2::impl
