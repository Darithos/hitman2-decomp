// FUN_0056f8c0 -- 0x0056F8C0 -- levelcontrol_if.cpp (module guess, census r1225): a script-interface handler: fetches an object through 0x0056D040 and increments
// its counter at +0x245 through 0x00508650; its stack argument is not read.
//
//   uint32_t __stdcall FUN_0056f8c0(uint32_t unused);   // RET 4; ECX not read (handed on unchanged to 0x0056D040, which ignores it); EAX = r (all 32 bits)
//
//   r = 0x0056D040();            // __cdecl, no argument (plain RET; it stores the incoming ECX into its own stack local and overwrites it before any read)
//   0x00508650(r);               // __thiscall, no argument: `inc dword ptr [ecx+0x245] ; ret` (never writes EAX)
//   return r;                    // EAX = r: 0x00508650 leaves 0x0056D040's EAX in place
//
// Referenced only by a pointer immediate in tracked code (0x0056CFAD: `push 0x0056F8C0` before a handler registration); no direct caller. Convention from the
// bytes: no register input, RET 4: declared in the __fastcall(ecx, edx, a) form with both registers unread. 0x0056D040 writes EAX on every path itself (it loads
// [0x006A8C64] before anything else), so its result needs no preload. r == 0 (0x0056D040's `xor eax,eax` path) makes 0x00508650 fault on [0x245] in the game,
// in the original and here alike (the lab mocks never dereference). No global is touched by this function itself.
// Size 15 (capstone: 0x0056F8C0..0x0056F8CE, ends in `ret 4`). Verified in the function lab (tests/lab/FUN_0056f8c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0056f8c0(void* /*ecx*/, void* /*edx*/, uint32_t /*unused*/) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x0056D040);
    h2::callThis<void>(0x00508650, (const void*)(uintptr_t)r);
    return r;
}

} // namespace h2::impl
