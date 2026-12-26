// ZHM2BaseCamera_FollowGeom -- 0x004EA330 -- (hm2basecamera.cpp) resolve the geometry reference stored in this+0x86: 0 when there is none, else
// 0x00424330(engine, [ref+0x72]) with engine = [[g_pSysInterface]+0x98] (GeomRefToPtr in the PS2 twin).
//
//   uint32_t __thiscall ZHM2BaseCamera_FollowGeom(void* this);      // plain RET, no stack argument (ECX read first); EAX = 0 or the result of 0x00424330 (all of EAX)
//
//   g = [this+0x86];  if (g == 0) return 0;                          // `mov eax,[ecx+0x86] ; test eax,eax ; jnz ; ret`: EAX = 0
//   id = [g+0x72];  sys = [0x006A8C64];  e = [sys+0x98];             // g_pSysInterface read once, unchecked
//   return 0x00424330(e, id);                                         // __thiscall, one stack argument (0x424330: `mov ecx,[ecx+4] ; jmp 0x428470`, which ends in RET 4)
//
// Callee-EAX: 0x00428470 starts with `mov eax,[esp+4]` and returns with EAX written on every path (`ret 4` after `test eax,eax`, or `mov eax,[eax+0x54]`): no preload needed.
// Verified in the function lab (tests/lab/ZHM2BaseCamera_FollowGeom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2BaseCamera_FollowGeom(void* self, void* /*edx*/) {
    const void* g = h2::rdp(self, 0x86);
    if (g == nullptr) return 0u;
    const uint32_t id = h2::rd<uint32_t>(g, 0x72);
    const void* sys = h2::gp(0x006A8C64);
    const void* engine = h2::rdp(sys, 0x98);
    return h2::callThis<uint32_t>(0x00424330, engine, id);
}

} // namespace h2::impl
