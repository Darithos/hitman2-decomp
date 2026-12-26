// FUN_005ec450 -- 0x005EC450 -- "did WaitForSingleObject(handle, 0) time out": the wait result == WAIT_TIMEOUT (0x102).
//
//   uint32_t __thiscall FUN_005ec450(void* this);                   // plain RET, no stack argument; ECX is not read; vtable data references only (0x00661764, 0x00661B8C, ..)
//
//   r = KERNEL32!WaitForSingleObject([0x006CB054], 0) ;             // call [0x0063B074] (IAT slot, __stdcall, 2 arguments, pops them)
//   cmp eax,0x102 ; setz al                                         // AL = (r == 0x102); the compare does not modify EAX
// EAX AT THE RET: only AL is written: EAX = (r & 0xFFFFFF00) | (r == 0x102 ? 1 : 0), r = the API's EAX. Not entryEax (EAX is overwritten by the first instruction).
// Global read: 0x006CB054 (a HANDLE value, not a pointer). The IAT dword is read at the call like the original; the lab points it at a mock (the real API never runs).
// Verified in the function lab (tests/lab/FUN_005ec450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec450(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Wait)(uint32_t, uint32_t);
    const uint32_t handle = h2::g<uint32_t>(0x006CB054);
    const uint32_t r = reinterpret_cast<Wait>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(handle, 0u);
    return (r & 0xFFFFFF00u) | (r == 0x102u ? 1u : 0u);
}

} // namespace h2::impl
