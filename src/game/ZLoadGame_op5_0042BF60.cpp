// ZLoadGame::operator>>(char*) -- 0x0042BF60 -- read a length-prefixed string through virtual slot 6 of the load object, return the object.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042BF60(ZLoadGame* this, char* dst);   // RET 4, returns this
//
// len = 0; vcall(this, slot 6, &len, 4);  if (len != 0) vcall(this, slot 6, dst, len);  else dst[0] = 0;  return this.
// (`len` is a local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZLoadGame_op5_0042BF60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_op5_0042BF60(void* self, void* /*edx*/, void* dst) {
    uint32_t len;
    h2::vcall<void>(self, 6, &len, 4u);
    if (len != 0) {
        h2::vcall<void>(self, 6, dst, len);
        return self;
    }
    wr<uint8_t>(dst, 0, 0);
    return self;
}

} // namespace h2::impl
