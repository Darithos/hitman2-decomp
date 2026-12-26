// ZSaveGame::operator<<(uint16) -- 0x0042BD80 -- write the 2-byte value through virtual slot 4 of the save object, return the object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042BD80(ZSaveGame* this, uint16 value);   // RET 4, returns this
//
// vcall(this, slot 4, &value, 2);  return this.   (The original passes the address of its own argument slot; the address of a local copy is the same
// thing for the callee, which only reads 2 bytes from it.) Verified in the function lab (tests/lab/ZSaveGame_op6_0042BD80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042BD80(void* self, void* /*edx*/, uint32_t value) {
    uint32_t v = value;
    h2::vcall<void>(self, 4, &v, 2u);
    return self;
}

} // namespace h2::impl
