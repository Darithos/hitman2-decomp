// ZLoadGame::ZLoadGame(char*, unsigned) -- 0x0042B790 -- constructor: install the vtable, clear three fields, run the helper at 0x0042B9B0 with (-1, -1), keep the two arguments.
//
//   ZLoadGame* __thiscall ZLoadGame_ctor_0042B790(ZLoadGame* this, uint32_t a1, uint32_t a2);          // RET 8; returns this
//
// this->0 = 0x0063B700 (vtable);  this->4 = this->8 = this->0xC = 0;
// 0x0042B9B0(this, -1, -1)  [original code: sets this->0x14 = -1, this->0x18 = -1];
// this->0x1C = a1;  this->0x20 = a2;  return this;
// The helper is called by its address (tier 3: a call into other original code). Verified in the function lab (tests/lab/ZLoadGame_ctor_0042B790.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_ctor_0042B790(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    wr<uint32_t>(self, 0x0, 0x0063B700u);
    wr<uint32_t>(self, 0x4, 0);
    wr<uint32_t>(self, 0x8, 0);
    wr<uint32_t>(self, 0xC, 0);
    h2::callThis<void>(0x0042B9B0u, self, 0xFFFFFFFFu, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x1C, a1);
    wr<uint32_t>(self, 0x20, a2);
    return self;
}

} // namespace h2::impl
