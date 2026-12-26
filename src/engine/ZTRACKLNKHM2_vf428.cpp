// ZTRACKLNKHM2 vtable slot 428 -- 0x0050CA40 -- for a non-zero argument: call GeomRefToPtr (0x00424330) on the engine object at g_pSysInterface+0x98 with the
// argument, and return the dword at its result +0x18; for a zero argument return -1.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf428(ZTRACKLNKHM2* this, uint32_t arg);   // RET 4; `this` is not used
//
// if (arg == 0) return 0xFFFFFFFF;                             // or eax,0xffffffff
// eax = 0x00424330(sys->0x98 /*ECX*/, arg)                       // direct __thiscall call, callee RET 4 (0x424330 jumps to 0x428470, RET 4 on both paths)
// return [eax+0x18];                                           // the full EAX is this dword
// The global (sys = [0x006A8C64], a pointer used unchecked) is read only on the non-zero path, as the original does. Verified in the function lab
// (tests/lab/ZTRACKLNKHM2_vf428.cpp), where the direct call is mocked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf428(void* /*self*/, void* /*edx*/, uint32_t arg) {
    if (arg == 0u) return 0xFFFFFFFFu;
    const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    const void* const r = h2::callThis<void*>(0x00424330, engine, arg);
    return rd<uint32_t>(r, 0x18);
}

} // namespace h2::impl
