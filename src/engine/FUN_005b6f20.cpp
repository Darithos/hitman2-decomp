// FUN_005b6f20 -- 0x005B6F20 (18 bytes) -- vtable slot 25 of the iozip table 0x0065F4B8 (the dword 0x0065F51C): hand the FILE* stored at *handle to the CRT
// routine 0x005A681F and return its result.
//
//   uint32_t __stdcall-shaped FUN_005b6f20(<ECX not read>, void** handle);     // RET 4 (one stack argument); ECX/EDX never read
//
//   mov eax,[esp+4] ; mov ecx,[eax] ; push ecx ; call 0x005A681F ; add esp,4 ; ret 4
//
// 0x005A681F is a CRT __cdecl routine with one argument (plain RET, the caller pops: `add esp,4`; it reads [ebp+8] = a FILE (fields +0x04, +0x10, ...),
// i.e. an fclose/fflush-style stream call). EAX = its result (it calls 0x005A6785 unconditionally first and ends in `or eax,-1` / loads: all of EAX is
// written on every path read). The `mov ecx,[eax]` only loads the argument (ECX is not an input). Convention: no ECX read, RET 4 -> the __stdcall form
// (`__fastcall(ecx, edx, handle)`); referenced by the table slot only (no direct caller in the census). No globals, no x87.
// Verified in the function lab (tests/lab/FUN_005b6f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6f20(void* /*ecx*/, void* /*edx*/, void* handle) {
    return h2::callCdecl<uint32_t>(0x005A681F, h2::rd<uint32_t>(handle, 0));
}

} // namespace h2::impl
