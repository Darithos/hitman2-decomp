// FUN_00416ff0 -- 0x00416FF0 (19 bytes) -- vtable slot 80 of the system-interface vtable 0x0063BEC0 (the dword 0x0063C000): is a key down right now?
// USER32!GetAsyncKeyState(vk) and bit 15 of the result.
//
//   uint32_t __thiscall FUN_00416ff0(void* this, int vk);       // ECX is never read; RET 4 (one stack argument)
//
//   mov eax,[esp+4] ; push eax ; call [0x0063B238] ; shr eax,15 ; and al,1 ; ret 4
//
// EAX = (GetAsyncKeyState(vk) >> 15) & 0xFFFFFF01: `and al,1` touches only AL, so bits 8..31 keep the shifted API result (all of EAX is defined by the
// API's EAX; returned in full). The API is called through the IAT slot 0x0063B238 (read at the call, like the original's `call [mem]`); it is __stdcall
// and pops its argument. Convention: no ECX read, RET 4 -> the __stdcall form of lab2_task.md (`__fastcall(ecx, edx, vk)`); a vtable slot, so callers
// pass ECX = the system interface, unread. No direct caller in the census (slot only). No globals (the IAT slot is .rdata), no x87.
// Verified in the function lab (tests/lab/FUN_00416ff0.cpp; the IAT slot is patched with a logging mock there). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00416ff0(void* /*ecx*/, void* /*edx*/, uint32_t vk) {
    typedef uint32_t(__stdcall * Api)(uint32_t);
    const uint32_t r = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B238)))(vk) >> 15;   // GetAsyncKeyState
    return (r & 0xFFFFFF00u) | (r & 1u);
}

} // namespace h2::impl
