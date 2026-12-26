// FUN_00413090 -- 0x00413090 (called from 0x0041304F with ECX = this: FUN_00413040's own this) -- float getter selected by an id with a 0x1000x range:
//   e = id; k = 0; if (id > 0x10002) { e = id - 3; k = 1; }                      (unsigned compare)
//   return *(float*)(this + 0x42 + 4*k)  if e == 0x10000
//          *(float*)(this + 0x4A + 4*k)  if e == 0x10001
//          *(float*)(this + 0x52 + 4*k)  otherwise
//
//   float __thiscall FUN_00413090(void* this, uint32_t id);   // RET 4; the float is left in ST0 (a plain FLD of the stored dword)
//
// Verified in the function lab (tests/lab/FUN_00413090.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

float __fastcall FUN_00413090(void* self, void* /*edx*/, uint32_t id) {
    uint32_t e = id;
    uint32_t k = 0;
    if (e > 0x10002u) { e -= 3; k = 1; }
    uintptr_t off;
    if (e == 0x10000u) off = 0x42;
    else if (e == 0x10001u) off = 0x4A;
    else off = 0x52;
    return h2::rd<float>(self, off + k * 4);
}

} // namespace h2::impl
