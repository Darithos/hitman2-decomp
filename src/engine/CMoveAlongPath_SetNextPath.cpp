// CMoveAlongPath_SetNextPath -- 0x005973C0 -- movealongpath.cpp: remember the NEXT path (by object id) to continue on: look the path object up in the engine and store it at this+0x53 with
// the start argument at this+0x45.
//
//   uint32_t __thiscall CMoveAlongPath_SetNextPath(void* this, uint32_t pathId, uint32_t startArg);     // RET 8
//
//   if (pathId == 0) return 0;                                  // EAX = the argument (`mov eax,[esp+4]`), which is zero here: all of EAX
//   eng = [[g_pSysInterface 0x006A8C64] + 0x98];                // the global is read AFTER the test
//   r1  = 0x00424330(eng, pathId);                              // __thiscall, RET 4 (tail jump to 0x00428470, which writes ALL of EAX on every path)
//   [this+0x53] = r1;  [this+0x45] = startArg;                  // odd offsets: the class is packed; startArg is re-read from its stack slot after the call (`mov ecx,[esp+0xc]`)
//   return r1;                                                  // EAX = the lookup result (not touched after the call)
//
// Global: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/CMoveAlongPath_SetNextPath.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMoveAlongPath_SetNextPath(void* self, void* /*edx*/, uint32_t pathId, uint32_t startArg) {
    if (pathId == 0u) return 0u;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, eng, pathId);
    h2::wr<uint32_t>(self, 0x53, r1);
    h2::wr<uint32_t>(self, 0x45, startArg);
    return r1;
}

} // namespace h2::impl
