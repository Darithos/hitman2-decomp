// ZROOM vtable slot 208 -- 0x0044F0C0 -- stub that only reports an assertion: call the global handler g_pInt3Handler [0x006A8C88] (or break when none is installed), return 0.
//
//   uint32_t __thiscall ZROOM_vf208(ZROOM* this, uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // RET 0x10; EAX = 0 on every path (`xor eax,eax; ret 0x10`)
//
//   h = [0x006A8C88];                  // read once
//   if (h) h();                        // `call eax`, EAX = h at the call, no arguments of its own, result ignored
//   else   INT3;                       // the original continues after the INT3 (0x0044F0D0: the INT3 sits at the address after the 16-byte body, followed by the very same
//                                      // `xor eax,eax; ret 0x10`, i.e. both paths share the epilogue)
//   return 0;
// EAX AT THE RET: `xor eax,eax` (a full write), never the handler's EAX. The four stack arguments and `this` are not read by this function.
//
// NOT CHECKED BY THE LAB (assumptions): (1) the handler is a plain no-argument function (cdecl = stdcall) that preserves EBX/ESI/EDI/EBP; the original calls it with the caller's
// ECX/EDX/stack arguments still in place (it would see the four arguments of this method above its return address), the reimplementation calls it with a clean stack; the lab mock
// only logs. (2) The INT3 path: without a debugger the game raises EXCEPTION_BREAKPOINT; the lab resumes after it with a vectored handler (installed in the test) in both runs.
// Verified in the function lab (tests/lab/ZROOM_vf208.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf208(void* /*self*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
    else __debugbreak();
    return 0u;
}

} // namespace h2::impl
