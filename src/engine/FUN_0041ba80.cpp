// FUN_0041ba80 -- 0x0041BA80 -- vtable slot 56 (0x0063C238) of the locked heap-wrapper class: unlock the heap critical section.
//
//   uint32_t __thiscall FUN_0041ba80(void* this);                      // plain RET; no stack argument; ECX unused; EAX = whatever KERNEL32!LeaveCriticalSection leaves in EAX
//
//   push 0x006A8314                       ; the address of the global CRITICAL_SECTION (address-of: not a read of the global)
//   call dword ptr [0x0063B0C8]           ; IAT slot of KERNEL32!LeaveCriticalSection (__stdcall, pops its 1 argument)
//   ret
// The EAX at the RET is the API's EAX (the function does nothing after the call); it is returned. The IAT slot is read at the call, like the original (`call [mem]`).
// The lab maps the exe with unresolved imports: the test patches the IAT slot 0x0063B0C8 with a logging __stdcall mock and restores it (the real API never runs; limit in the
// test header).
// Verified in the function lab (tests/lab/FUN_0041ba80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041ba80(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(void*);
    return reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B0C8)))(h2::gaddr(0x006A8314));
}

} // namespace h2::impl
