// ZLoadGame::operator>>(REFTAB&) -- 0x0042C010 -- hand the object to virtual slot 10 of this object, return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042C010(ZLoadGame* this, void* obj);                        // RET 4, returns this (the result of slot 10 is not used)
//
// vcall(this, slot 10, obj);  return this. Verified in the function lab (tests/lab/ZLoadGame_op5_0042C010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5_0042C010(void* self, void* /*edx*/, void* obj) {
    h2::vcall<void>(self, 10, obj);
    return self;
}

} // namespace h2::impl
