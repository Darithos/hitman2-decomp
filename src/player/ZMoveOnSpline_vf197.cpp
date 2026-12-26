// ZMoveOnSpline vtable slot 197 -- 0x005934B0 -- return this->+0xEA when the object at g_pSysInterface+0x189C is non-zero, else 0.
//
//   uint32_t __thiscall ZMoveOnSpline_vf197(ZMoveOnSpline* this);     // RET; EAX = the full result
//
// sys = [0x006A8C64];                         // g_pSysInterface (global POINTER, read unchecked)
// if (dword [sys+0x189C] == 0) return 0;      // xor eax,eax
// return dword [this+0xEA];                   // mov eax,[ecx+0xea]
// No call. Verified in the function lab (tests/lab/ZMoveOnSpline_vf197.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZMoveOnSpline_vf197(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    if (rd<uint32_t>(sys, 0x189C) == 0u) return 0u;
    return rd<uint32_t>(self, 0xEA);
}

} // namespace h2::impl
