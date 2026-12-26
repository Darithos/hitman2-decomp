// FUN_0040f100 -- 0x0040F100 -- create (truncate) a file for writing, hand the handle to slot 7 (close it) and report success.
//
//   uint32_t __thiscall FUN_0040f100(void* this, const char* path);              // RET 4: one stack argument; ECX = this (kept in ESI for the virtual call); vtable slot 6 of the class at 0x0063BA40 (data ref 0x0063BA58)
//
//   h = CreateFileA(path, 0x40000000 /*GENERIC_WRITE*/, 0, 0, 2 /*CREATE_ALWAYS*/, 0x80 /*NORMAL*/, 0);      // call [0x0063B1A0], __stdcall, 7 arguments
//   if (h == 0xFFFFFFFF) return 0xFFFFFF00;                          // `xor al,al` with EAX = -1: EAX = 0xFFFFFF00, NOT 0
//   r = this.vf7(h);                                                 // call [vt+0x1C], ECX = this, one stack argument (target 0x0040EE10 = `jmp [0x0063B1A4]`, KERNEL32!CloseHandle, writes all of EAX)
//   return (r & 0xFFFFFF00) | 1;                                     // `mov al,1`: only AL is written, bits 8..31 are the slot-7 result's
//
// EAX AT THE RET: path 1 = 0xFFFFFF00 (EAX was the API result -1, AL cleared). Path 2 = (vf7 result & 0xFFFFFF00) | 1. Callee-EAX: the slot-7 target of the receiver's class (0x0040EE10, a jump into
// CloseHandle) always writes EAX, and no other vtable in the image holds this class's slot 3 (0x0040EDD0), so no subclass overrides it; a plain virtual call is enough (no EAX preload).
// Verified in the function lab (tests/lab/FUN_0040f100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f100(void* self, void* /*edx*/, const char* path) {
    typedef uint32_t(__stdcall * CreateFileA_t)(const char*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t h = reinterpret_cast<CreateFileA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1A0)))(path, 0x40000000u, 0u, 0u, 2u, 0x80u, 0u);
    if (h == 0xFFFFFFFFu) return 0xFFFFFF00u;
    const uint32_t r = h2::vcall<uint32_t>(self, 7, h);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
