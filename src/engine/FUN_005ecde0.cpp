// FUN_005ecde0 -- 0x005ECDE0 -- vtable method (slot 36 of the sound classes with vtables 0x00661730 ...; no direct caller): a field of the system interface, chosen by whether the object at
// sys+0x170C exists. A getter that ignores `this`.
//
//   uint32_t __thiscall FUN_005ecde0(void* this);      // plain RET, no stack argument, ECX unused; EAX = the loaded dword (all of EAX on both paths)
//
//   sys = [[0x006643D8]];                              // 0x006643D8 is an .rdata cell holding 0x006A8C64 (&g_pSysInterface); sys = g_pSysInterface, used unchecked
//   o = [sys+0x170C];
//   if (o != 0) return [o+0x128];
//   return [sys+0x7D8];
// Globals: 0x006643D8 (.rdata constant, read with g<>); g_pSysInterface 0x006A8C64 read once through h2::gp (pointer fixture in the lab test).
// Verified in the function lab (tests/lab/FUN_005ecde0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ecde0(void* /*ecx*/, void* /*edx*/) {
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const o = h2::rdp(sys, 0x170C);
    if (o != nullptr) return h2::rd<uint32_t>(o, 0x128);
    return h2::rd<uint32_t>(sys, 0x7D8);
}

} // namespace h2::impl
