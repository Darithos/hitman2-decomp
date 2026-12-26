// FUN_00461990 -- 0x00461990 -- zactionarbiter.cpp: try to accept an action reference: resolve `ref` through the engine object (0x00424330 = GeomRefToPtr, __thiscall on [g_pSysInterface+0x98], one stack
// argument, RET 4, a tail jump into 0x00428470); when it resolves and 0x00461850 (__thiscall on this, no stack argument, plain RET, writes only AL) says yes, call 0x00461CA0(ref, ref) (RET 8) and return 1.
//
//   uint32_t __thiscall FUN_00461990(void* this, uint32_t ref);   // RET 4; EAX = 1 on success, 0 otherwise (`mov eax,1` / `xor eax,eax`: full EAX)
//
// Global: g_pSysInterface 0x006A8C64 read once (`mov eax,[0x006A8C64]`, unchecked, then `mov ecx,[eax+0x98]`). The result of 0x00424330 is only tested for zero, that of 0x00461850 only in AL.
// Verified in tests/lab/FUN_00461990.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461990(void* self, void* /*edx*/, uint32_t ref) {
    void* const sys = h2::gp(0x006A8C64);
    if (h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), ref) == 0) return 0u;
    if ((h2::callThis<uint32_t>(0x00461850, self) & 0xFFu) == 0) return 0u;
    h2::callThis<uint32_t>(0x00461CA0, self, ref, ref);
    return 1u;
}

} // namespace h2::impl
