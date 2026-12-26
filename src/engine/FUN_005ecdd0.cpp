// FUN_005ecdd0 -- 0x005ECDD0 -- vtable method (slot 9 of the sound classes with vtables 0x00661730 ...; no direct caller): signal the OS event whose handle is stored in the global 0x006CD068.
//
//   uint32_t __thiscall FUN_005ecdd0(void* this);      // plain RET, no stack argument, ECX unused; EAX = whatever KERNEL32!SetEvent leaves in EAX (all of it)
//
//   h = [0x006CD068];
//   return call [0x0063B1CC](h);                       // IAT slot of KERNEL32!SetEvent, __stdcall with one stack argument (pops it); the slot is read at the call
// The EAX at the RET is the API's EAX (nothing happens after the call); it is returned in full.
// Globals: 0x006CD068 (.data, read, 4 bytes, the event handle; written by FUN_005ed010).
// The lab maps the exe with unresolved imports: the test patches the IAT dword 0x0063B1CC with a logging __stdcall mock and restores it; the real API never runs.
// Verified in the function lab (tests/lab/FUN_005ecdd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ecdd0(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t);
    const uint32_t h = h2::g<uint32_t>(0x006CD068);
    return reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1CC)))(h);
}

} // namespace h2::impl
