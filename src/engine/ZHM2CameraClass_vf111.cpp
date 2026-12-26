// ZHM2CameraClass::vf111 -- 0x004ED260 -- take over the dword at +0x19A (unaligned) from another object, when that object answers vf115(0x400424).
//
//   uint32_t __thiscall ZHM2CameraClass_vf111(ZHM2CameraClass* this, const void* other);               // RET 4; EAX = the result of other.vf115 (full register)
//
// r = other.vf115(0x400424);  if (r & 0xFF) this->0x19A = other->0x19A;  return r;
// EAX AT THE RET: the original tests AL after the call and then only loads/stores through ECX, so EAX at the RET is the vf115 result in FULL, on both paths (it was declared void
// until 2026-10-11). The only implementation of slot 115 (0x0043E880, class-id lookup) returns AL = 0 with EAX = 0 (list exhausted) or AL = 1 with the upper 24 bits of the matching node
// pointer; it loads EAX before any RET and never hands back the EAX it was entered with, so a plain virtual call reproduces EAX exactly.
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf111.cpp, full EAX compared; the mock leaves random junk above AL). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2CameraClass_vf111(void* self, void* /*edx*/, const void* other) {
    const uint32_t r = h2::vcall<uint32_t>(other, 115, 0x400424u);
    if ((r & 0xFFu) == 0) return r;
    wr<uint32_t>(self, 0x19A, rd<uint32_t>(other, 0x19A));
    return r;
}

} // namespace h2::impl
