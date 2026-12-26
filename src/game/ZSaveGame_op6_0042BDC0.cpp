// ZSaveGame::operator<<(TIMETYPE) -- 0x0042BDC0 -- write the 4-byte value through virtual slot 4 of the save object, return the object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042BDC0(ZSaveGame* this, TIMETYPE value);   // RET 4, returns this
//
// vcall(this, slot 4, &value, 4);  return this.   (The original passes the address of its own argument slot; the address of a local copy is the same
// thing for the callee, which only reads 4 bytes from it.) Verified in the function lab (tests/lab/ZSaveGame_op6_0042BDC0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042BDC0(void* self, void* /*edx*/, uint32_t value) {
    uint32_t v = value;
    h2::vcall<void>(self, 4, &v, 4u);
    return self;
}

} // namespace h2::impl
