// FUN_005e3980 -- 0x005E3980 -- vtable method (slot 15 of the class with vtable 0x00661360): a stdcall-looking wrapper around 0x005E21E0 with both arguments passed in REGISTERS.
//
//   uint32_t __thiscall FUN_005e3980(void* this /*unused*/, uint32_t a0, uint32_t a1);       // RET 8 (data ref 0x006613A0: vtable-only slot)
//
//   return 0x005E21E0(ECX = a0, EDX = a1);     // `mov edx,[esp+8] ; mov ecx,[esp+4] ; call`: a TRUE REGISTER CONVENTION (the callee reads ECX and EDX, no stack arguments, plain RET)
// 0x005E21E0 writes EAX as its first instruction (`mov eax,fs:[0]`: it sets up SEH), so its result is fully defined: no preload is needed. It allocates an object (0x48 bytes) through 0x005D4FD0 and
// constructs it (0x005E20F0), or returns 0.
// Verified in the function lab (tests/lab/FUN_005e3980.cpp; the mock logs ECX and EDX). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e3980(void* /*ecx*/, void* /*edx*/, uint32_t a0, uint32_t a1) {
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005E21E0))(a0, a1);
}

} // namespace h2::impl
