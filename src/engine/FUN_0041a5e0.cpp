// FUN_0041a5e0 -- 0x0041A5E0 -- hand a non-empty C string to one of two methods of the object in g_pSysInterface (0x006A8C64): a2 is tried first, then a1.
//
//   uint32_t __stdcall-like FUN_0041a5e0(const char* a1, const char* a2);   // RET 8, ECX is NOT read (the single caller 0x00418C34 loads it but the function overwrites it)
//   written here as uint32_t __fastcall FUN_0041a5e0(void* /*ecx*/, void* /*edx*/, const char* a1, const char* a2)
//
//   if (a2 && *a2) return 0x0041A060(g_pSysInterface /*ECX*/, a2);     __thiscall, RET 4 (SEH frame, 125 bytes)
//   if (a1 && *a1) return 0x00419FE0(g_pSysInterface /*ECX*/, a1);     __thiscall, RET 4
//   return a1;                                                          (a1 is null or points at an empty string: EAX = a1 = [esp+4], the last value loaded into EAX)
//
// The global is only handed to the callees as ECX (never dereferenced here): a plain h2::gp read, once per path. a2 is [esp+8], a1 is [esp+4].
// EAX AT THE RET: the call paths return the callee's EAX (both end `... call ; mov ecx,[..] ; pop esi ; ... ret 4` and write EAX on every path: tools/audit_callee_eax.py, not
// leaky); the empty path returns a1 in full.
// Verified in the function lab (tests/lab/FUN_0041a5e0.cpp), both callees mocked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a5e0(void* /*ecx*/, void* /*edx*/, const char* a1, const char* a2) {
    if (a2 != nullptr && *a2 != 0) {
        return h2::callThis<uint32_t>(0x0041A060, h2::gp(0x006A8C64), reinterpret_cast<uint32_t>(a2));
    }
    if (a1 != nullptr && *a1 != 0) {
        return h2::callThis<uint32_t>(0x00419FE0, h2::gp(0x006A8C64), reinterpret_cast<uint32_t>(a1));
    }
    return reinterpret_cast<uint32_t>(a1);
}

} // namespace h2::impl
