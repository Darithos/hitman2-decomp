// ZSaveGame::operator<<(LINKREFTAB&) -- 0x0042C030 -- hand the object to virtual slot 7 of this object, return the object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042C030(ZSaveGame* this, void* obj);                        // RET 4, returns this (the result of slot 7 is not used)
//
// vcall(this, slot 7, obj);  return this. Verified in the function lab (tests/lab/ZSaveGame_op6_0042C030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042C030(void* self, void* /*edx*/, void* obj) {
    h2::vcall<void>(self, 7, obj);
    return self;
}

} // namespace h2::impl
