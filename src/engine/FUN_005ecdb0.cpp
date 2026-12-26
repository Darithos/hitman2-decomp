// FUN_005ecdb0 -- 0x005ECDB0 -- vtable method (slot 8 of the sound classes with vtables 0x00661730 ...; no direct caller): poll the OS handle stored in the global 0x006CB058 with a zero
// timeout and report whether the wait succeeded (API result == 0).
//
//   uint32_t __thiscall FUN_005ecdb0(void* this);      // plain RET, no stack argument, ECX unused; EAX = (-r & 0xFFFFFF00) | (r == 0 ? 1 : 0), r = the API's result
//
//   h = [0x006CB058];
//   r = call [0x0063B074](h, 0);                       // IAT slot, __stdcall with two stack arguments (`push 0 ; push eax` = (handle, timeout 0)); pops them itself.
//                                                      // The slot is read at the call, like `call dword ptr [mem]`.
//   neg eax ; sbb al,al ; inc al                       // EAX = -r; CF = (r != 0); AL = -CF; AL = AL + 1 = (r == 0). Bits 8..31 stay those of -r.
//   return (0 - r) & 0xFFFFFF00 | (r == 0)
// (0x0063B074 is the IAT slot of KERNEL32!WaitForSingleObject: result 0 = WAIT_OBJECT_0 = signalled, so the function is "is the event signalled".)
// Globals: 0x006CB058 (.data, read, 4 bytes, the handle value).
// The lab maps the exe with unresolved imports: the test patches the IAT dword 0x0063B074 with a logging __stdcall mock and restores it; the real API never runs.
// Verified in the function lab (tests/lab/FUN_005ecdb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ecdb0(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t, uint32_t);
    const uint32_t h = h2::g<uint32_t>(0x006CB058);
    const uint32_t r = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(h, 0u);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
