// ZActor::SMoveType::GetAnimHeader -- 0x00463560 -- the animation header of a move type: 0 when this[0] (an offset) is 0, else this[0] + the base address stored at engine+0x40.
// Callers: ActivateBaseMove 0x0046790B, UpdateFootSteps 0x00467BB2, UpdateBaseMoveFrame, ReplaceMove, SetActiveMoveSet ...: `mov ecx,obj ; call` (EAX is used as a pointer).
//
//   uint32_t __thiscall ZActor_SMoveType_GetAnimHeader(void* this);       // plain RET, no stack argument; EAX = 0 or offset + base (all of EAX)
//
//   m = [this];  if (m == 0) return 0;  return [ [ [0x006A8C64] + 0x98 ] + 0x40 ] + m;
//
// The global g_pSysInterface (0x006A8C64) and the engine object at +0x98 are dereferenced unchecked (only on the non-zero path). The PS2 twin reads `g_pSysInterface+0xB4` (a PS2 field
// offset; the PC asm is the truth: +0x98).
// Verified in the function lab (tests/lab/ZActor_SMoveType_GetAnimHeader.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_SMoveType_GetAnimHeader(void* self, void* /*edx*/) {
    const uint32_t m = h2::rd<uint32_t>(self, 0);
    if (m == 0u) return 0u;
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    return h2::rd<uint32_t>(engine, 0x40) + m;
}

} // namespace h2::impl
