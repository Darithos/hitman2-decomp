// FUN_005ebb50 -- 0x005EBB50 -- "is the event/handle in the global 0x006CB054 signalled right now": WaitForSingleObject(handle, 0) == WAIT_OBJECT_0.
//
//   uint32_t __thiscall FUN_005ebb50(void* this);                   // plain RET, no stack argument; ECX is not read; vtable data reference only (0x00661598)
//
//   r = KERNEL32!WaitForSingleObject([0x006CB054], 0) ;             // call [0x0063B074] (IAT slot, __stdcall, 2 arguments, pops them)
//   neg eax ; sbb al,al ; inc al                                    // AL = (r == 0), computed with CF = (r != 0)
// EAX AT THE RET: only AL is rewritten, bits 8..31 are those of -r (`neg eax`): EAX = ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0). Not entryEax (EAX is overwritten by the first instruction).
// Global read: 0x006CB054 (a HANDLE value, not a pointer). The IAT dword is read at the call like the original (`call [mem]`); the lab points it at a mock (the real API never runs).
// Verified in the function lab (tests/lab/FUN_005ebb50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ebb50(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Wait)(uint32_t, uint32_t);
    const uint32_t handle = h2::g<uint32_t>(0x006CB054);
    const uint32_t r = reinterpret_cast<Wait>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(handle, 0u);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
