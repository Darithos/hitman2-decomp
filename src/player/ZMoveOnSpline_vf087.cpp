// ZMoveOnSpline vtable slot 87 -- 0x00592930 -- message handler: for message 0x401 call the global hook g_pInt3Handler (or break), then forward every message to the base handler 0x0043E7D0.
//
//   uint32_t __thiscall ZMoveOnSpline_vf087(ZMoveOnSpline* this, uint32_t msg, uint32_t arg);    // RET 8; EAX = the result of 0x0043E7D0 (always 0: `xor eax,eax; ret 8`)
//
// if ((uint16_t)msg == 0x401) {                       // `cmp di,0x401`: ONLY the low 16 bits of the first argument are compared
//     fn = [0x006A8C88];                              // g_pInt3Handler (a global function pointer, also read by AllocEntity 0x0043EE00 / GetSafePointer)
//     if (fn) fn();                                   // `call eax`: no arguments, result ignored
//     else __debugbreak();                            // `int3`, and then execution simply continues (falls into the forward below)
// }
// return 0x0043E7D0(this /*ECX, not read by the callee*/, msg, arg);   // __thiscall-style, 2 stack arguments (RET 8); the original re-reads `arg` from the stack AFTER the hook call
//
// Both original paths end in the very same call (`mov eax,[esp+0x10]; push eax; push edi; mov ecx,esi; call 0x0043E7D0`), so EAX = that callee's result.
// EAX AT THE RET: 0x0043E7D0 is `mov eax,[esp+8]; mov edx,[esp+4]; push..; call 0x0043E820; xor eax,eax; ret 8` - it writes all of EAX (0) on its only path (audit_callee_eax: not leaky).
// The hook's own result is overwritten, so nothing of it reaches EAX.
//
// NOT CHECKED BY THE LAB (assumptions; this is a message handler like the three that crashed the game after lab verification - read this list): (1) the hook at 0x006A8C88 is a
// plain no-argument function (cdecl = stdcall for zero arguments) that preserves EBX/ESI/EDI/EBP; the lab uses a mock function that only logs; the original keeps `this` (ESI) and the
// first argument (EDI) in callee-saved registers across it, a C++ call does the same; EAX/ECX/EDX are clobbered by it in both versions (ECX is reloaded before the forward);
// (2) the INT3 path: in the game an INT3 without a debugger raises EXCEPTION_BREAKPOINT; the lab skips it with a vectored handler in both the original and the reimplementation;
// (3) 0x0043E7D0 ignores ECX and reads its two arguments at [esp+4]/[esp+8] only - the mock logs ECX = this, so the receiver is still passed correctly.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf087(void* self, void* /*edx*/, uint32_t msg, uint32_t arg) {
    if (static_cast<uint16_t>(msg) == 0x401) {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(fn))();
        else __debugbreak();
    }
    return h2::callThis<uint32_t>(0x0043E7D0, self, msg, arg);
}

} // namespace h2::impl
