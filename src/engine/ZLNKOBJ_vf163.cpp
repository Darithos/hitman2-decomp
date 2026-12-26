// ZLNKOBJ::vf163 -- 0x0047CAF0 -- call vf162 and then vf39 with the same two arguments.
//
//   uint32_t __thiscall ZLNKOBJ_vf163(ZLNKOBJ* this, uint32_t a, uint32_t b);                         // RET 8; RETURNS the result of the vf39 call (EAX passes straight through)
//
// this.vf162(a, b);  return this.vf39(a, b);
// EAX AUDIT: the last instruction before RET is the vf39 call (the pops do not touch EAX); the vf162 result is dropped. Callers read EAX.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf163.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf163(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::vcall<void>(self, 162, a, b);
    return h2::vcall<uint32_t>(self, 39, a, b);
}

} // namespace h2::impl
