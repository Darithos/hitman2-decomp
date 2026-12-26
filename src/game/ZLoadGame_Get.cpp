// ZLoadGame::Get(uint32*) (virtual) -- 0x0042BAC0 -- read 4 bytes into the destination through virtual slot 6 of the load object.
//
//   uint32_t __thiscall ZLoadGame_Get(ZLoadGame* this, uint32_t* dst);       // RET 4; whatever slot 6 returns is returned unchanged
//
// return vcall(this, slot 6, dst, 4). Verified in the function lab (tests/lab/ZLoadGame_Get.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_Get(void* self, void* /*edx*/, void* dst) {
    return h2::vcall<uint32_t>(self, 6, dst, 4u);
}

} // namespace h2::impl
