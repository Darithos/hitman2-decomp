// FUN_005ebb70 -- 0x005EBB70 -- ResetEvent on the handle in the global 0x006CB054; returns the API's result.
//
//   uint32_t __thiscall FUN_005ebb70(void* this);                   // plain RET, no stack argument; ECX is not read; vtable data reference only (0x0066159C)
//
//   return KERNEL32!ResetEvent([0x006CB054]) ;                      // call [0x0063B1D0] (IAT slot, __stdcall, 1 argument, pops it); nothing happens after the call
// EAX AT THE RET: whatever the API leaves in EAX (a BOOL in the real API), returned in full. The IAT dword is read at the call like the original; the lab points it at a mock.
// Global read: 0x006CB054 (a HANDLE value, not a pointer).
// Verified in the function lab (tests/lab/FUN_005ebb70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ebb70(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t);
    const uint32_t handle = h2::g<uint32_t>(0x006CB054);
    return reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1D0)))(handle);
}

} // namespace h2::impl
