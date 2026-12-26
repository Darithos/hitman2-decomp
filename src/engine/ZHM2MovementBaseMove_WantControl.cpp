// ZHM2MovementBaseMove_WantControl -- 0x005293B0 -- zhitman2movements.cpp: asks whether the movement wants control. v = the flag dword at [[this+4]+0x440]:
//   bits 13/14 (0x6000) set  -> AL = 0;   else any of bits 0,1,3,4 (0x1B) set -> AL = 1;
//   else with p = [this+0x44C]: ([p+0xB61] & 0x20) && (v & 1) -> AL = 1 (can never be true here: v & 0x1B is already zero on this path);  else AL = ([p+0xD5A] != 0).
//
//   uint32_t __thiscall ZHM2MovementBaseMove_WantControl(void* this, uint32_t, uint32_t, uint32_t);   // RET 12 (three stack arguments, never read); only AL is defined by the original
//
// EAX: the original writes only AL (mov al,1 / xor al,al / setnz al) on top of the value it loaded: EAX bits 8..31 = bits 8..31 of v (paths 0 and 1) or of the dword [p+0xD5A]
// (last path) exactly; reproduced here, no entryEax needed. cov_waiver +0x2A..+0x2E (mov al,1 ; ret 0xC at 0x005293DA): unreachable, it needs (v & 0x1B) == 0 (else the
// earlier test al,0x1b path returned) and (v & 1) != 0 at the same time.
// Verified in the function lab (tests/lab/ZHM2MovementBaseMove_WantControl.cpp). Not hooked into the game. Size 66.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementBaseMove_WantControl(void* self, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    const uint32_t v = h2::rd<uint32_t>(h2::rdp(self, 0x4), 0x440);
    if (v & 0x6000u) return v & 0xFFFFFF00u;
    if (v & 0x1Bu) return (v & 0xFFFFFF00u) | 1u;
    void* const p = h2::rdp(self, 0x44C);
    if ((h2::rd<uint8_t>(p, 0xB61) & 0x20u) && (v & 1u)) return (v & 0xFFFFFF00u) | 1u;     // dead path (see header)
    const uint32_t w = h2::rd<uint32_t>(p, 0xD5A);
    return (w & 0xFFFFFF00u) | (w != 0 ? 1u : 0u);
}

} // namespace h2::impl
