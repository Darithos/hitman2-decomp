// FUN_00410220 -- 0x00410220 -- free disk space of a directory: KERNEL32!GetDiskFreeSpaceExA(path, &freeToCaller, &total, &totalFree), returned as a 64-bit value (0 when the call failed).
//
//   uint64_t __thiscall FUN_00410220(void* this /*unused*/, const char* path);     // RET 4: one stack argument; ECX not read; the 64-bit result is returned in EDX:EAX (EAX = low dword, EDX = high dword); vtable slot 73 of the class at 0x0063BA40 (data ref 0x0063BB64)
//
//   uint32_t buf[6];                                                 // `sub esp,0x18`: three 8-byte ULARGE_INTEGER slots at +0x00, +0x08, +0x10
//   r = GetDiskFreeSpaceExA(path, &buf[0] /*+0x00*/, &buf[4] /*+0x10*/, &buf[2] /*+0x08*/);       // call [0x0063B0AC], __stdcall, 4 arguments (pushed +0x08, +0x10, +0x00, path)
//   if (r) return buf[0..1];                                         // EAX = buf[0], EDX = buf[1] (the slot at +0x00)
//   return 0;                                                        // EAX = EDX = 0 (`xor eax,eax ; xor edx,edx`)
//
// EAX/EDX: written on both paths (mov/mov or xor/xor): the full 64-bit pair is the result (the API's own EAX does not reach it). The hook stub / generator must hand EDX back.
// The IAT slot is read at the call. The lab points it at a logging __stdcall mock that fills ALL 0x18 bytes through the three pointers (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_00410220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint64_t __fastcall FUN_00410220(void* /*ecx*/, void* /*edx*/, const char* path) {
    typedef uint32_t(__stdcall * GetDiskFreeSpaceExA_t)(const char*, uint32_t*, uint32_t*, uint32_t*);
    uint32_t buf[6];
    if (reinterpret_cast<GetDiskFreeSpaceExA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B0AC)))(path, &buf[0], &buf[4], &buf[2]) != 0u)
        return (static_cast<uint64_t>(buf[1]) << 32) | buf[0];
    return 0u;
}

} // namespace h2::impl
