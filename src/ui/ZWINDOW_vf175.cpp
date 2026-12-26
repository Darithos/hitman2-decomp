// ZWINDOW::vf175 -- 0x004C41A0 -- vf48(0); report false.
//
//   bool __thiscall ZWINDOW_vf175(ZWINDOW* this, uint32_t, uint32_t);                                 // RET 8 (both arguments unused); AL = 0 (the rest of EAX is vf48's, low byte cleared)
//
// this.vf48(0);  return false;
// Verified in the function lab (tests/lab/ZWINDOW_vf175.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZWINDOW_vf175(void* self, void* /*edx*/, uint32_t, uint32_t) {
    h2::vcall<void>(self, 48, 0u);
    return false;
}

} // namespace h2::impl
