// FUN_005bf8a0 -- 0x005BF8A0 -- zbasegeom.cpp (module guess): forward to slot 49 (+0xC4) of the system interface: `return sys->vf49(ret, a)`, a
// by-value result written through the hidden pointer `ret`, which is returned. A virtual method (the table at 0x0065F614 holds it; no direct caller),
// census r1225 (no Ghidra function).
//
//   uint32_t __thiscall FUN_005bf8a0(void* this, void* ret, uint32_t a);   // RET 8; ECX (this) is not used: `push ecx` only reserves a frame dword
//
//   sys = [[0x006643D8]] ;      // 0x006643D8 is a .rdata dword holding 0x006A8C64 (&g_pSysInterface): one constant load, then the global
//   sys->vf49(ret, a) ;         // call [[sys]+0xC4]; pops 8: the frame balances only so (after it: pop esi / pop ecx / ret 8)
//   return ret ;
// The original also stores 0 into its reserved dword ([esp+0xc] at the call = the `push ecx` slot) before the call and pops it into ECX at the end:
// a dead local below the caller's ESP, not passed to the callee, not reproduced (ECX is not part of the result).
// Receiver: g_pSysInterface's object (the class of the system interface), slot 49.
// EAX AT THE RET: `ret` (the first argument), all 32 bits; the slot's EAX is overwritten.
// Verified in the function lab (tests/lab/FUN_005bf8a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bf8a0(void* /*ecx*/, void* /*edx*/, uint32_t ret, uint32_t a) {
    void* sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    h2::vcall<uint32_t>(sys, 49, ret, a);
    return ret;
}

} // namespace h2::impl
