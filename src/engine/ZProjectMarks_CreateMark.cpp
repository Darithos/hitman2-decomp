// ZProjectMarks_CreateMark -- 0x0044C260 -- forwarding wrapper: call the big mark builder 0x0044C2A0 with a 16-byte scratch block filled with the fourth argument.
//
//   uint32_t __thiscall ZProjectMarks_CreateMark(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10
//
//   buf[4] = { a4, a4, a4, a4 };                                    // `sub esp,0x10` frame: the four dwords are all written with a4 before the call
//   return 0x0044C2A0(this, a1, a2, a3, a3, buf);                   // __thiscall (ECX = this untouched), RET 0x14, FIVE stack arguments pushed as (buf, a3, a3, a2, a1); the caller frees buf (`add esp,0x10`)
//
// The pushes (read from the asm): `lea eax,[esp] ; push eax` = buf, then a3 pushed TWICE (`mov eax,[esp+0x20]` before and after one push), then a2, then a1. 0x0044C2A0's RET 0x14 confirms five.
// R2: buf is the original's whole 0x10-byte frame region (the callee may write all of it; the lab mock rewrites all 16 bytes).
// EAX = the result of 0x0044C2A0 (it writes EAX = 0 on its only RET: every path there passes `test eax,eax ; jz`), so a plain call returns the original's EAX.
// Callers: 0x0044D5DC (ZBulletMarks_CreateBulletMark), 0x0044DAA8, 0x0044DEF4: ECX = this.
// Verified in the function lab (tests/lab/ZProjectMarks_CreateMark.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZProjectMarks_CreateMark(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    uint32_t buf[4];
    buf[0] = a4;
    buf[2] = a4;
    buf[1] = a4;
    buf[3] = a4;
    return h2::callThis<uint32_t>(0x0044C2A0, self, a1, a2, a3, a3, static_cast<uint32_t*>(buf));
}

} // namespace h2::impl
