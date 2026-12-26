// ZLoadGame::operator>>(LINKREFTAB&) -- 0x0042C050 -- hand the object to virtual slot 9 of this object, return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042C050(ZLoadGame* this, void* obj);                        // RET 4, returns this (the result of slot 9 is not used)
//
// vcall(this, slot 9, obj);  return this. Verified in the function lab (tests/lab/ZLoadGame_op5_0042C050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5_0042C050(void* self, void* /*edx*/, void* obj) {
    h2::vcall<void>(self, 9, obj);
    return self;
}

} // namespace h2::impl
