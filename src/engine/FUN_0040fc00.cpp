// FUN_0040fc00 -- 0x0040FC00 -- read the system time as a 64-bit FILETIME (KERNEL32!GetSystemTimeAsFileTime) and return it in EDX:EAX.
//
//   uint64_t __thiscall FUN_0040fc00(void* this /*unused*/);        // plain RET, no stack argument; ECX not read; the 64-bit result is returned in EDX:EAX (EAX = dwLowDateTime, EDX = dwHighDateTime); vtable slot 10 of the class at 0x0063BA40 (data ref 0x0063BA68)
//
//   uint32_t ft[2];                                                  // `sub esp,8`
//   GetSystemTimeAsFileTime(ft);                                     // call [0x0063B098], __stdcall, 1 argument (the API's own EAX is dead: nothing reads it)
//   return ft;                                                       // `mov eax,[esp] ; mov edx,[esp+4]`: EAX = ft[0], EDX = ft[1]
//
// EAX/EDX: both are loaded from the buffer, so the full 64-bit pair is the result; callers may read EDX (the hook stub / generator must hand EDX back).
// The IAT slot is read at the call. The lab points it at a logging __stdcall mock that fills the 8 bytes (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_0040fc00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint64_t __fastcall FUN_0040fc00(void* /*ecx*/, void* /*edx*/) {
    typedef void(__stdcall * GetSystemTimeAsFileTime_t)(uint32_t*);
    uint32_t ft[2];
    reinterpret_cast<GetSystemTimeAsFileTime_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B098)))(ft);
    return (static_cast<uint64_t>(ft[1]) << 32) | ft[0];
}

} // namespace h2::impl
