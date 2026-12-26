// ZBulletMarks vtable slot 6 -- 0x0044D550 -- forward the single argument to 0x0044C110 and normalise the AL result to 0/1.
//
//   uint32_t __thiscall ZBulletMarks_vf006(ZBulletMarks* this, uint32_t arg);               // RET 4; EAX = (callee EAX & 0xFFFFFF00) | (callee AL != 0)
//
// r = 0x0044C110(this, arg)              (__thiscall, one stack arg, RET 4)
// test al, al ; setnz al ; ret 4         -> only AL is written: EAX bits 8..31 stay whatever the callee left in them (NOT zero, NOT the caller's EAX).
//
// Returned as a full uint32_t on purpose (a bool would put compiler junk in bits 8..31); the lab compares all 32 bits.
// Verified in the function lab (tests/lab/ZBulletMarks_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBulletMarks_vf006(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t r = h2::callThis<uint32_t>(0x0044C110, self, arg);
    return (r & 0xFFFFFF00u) | (((r & 0xFFu) != 0u) ? 1u : 0u);
}

} // namespace h2::impl
