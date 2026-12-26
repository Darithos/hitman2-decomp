// ZAllocMany vtable slot 171 -- 0x00460990 -- scalar-deleting-destructor shape: run the destructor body, and complain through the global assert handler when asked to delete.
//
//   uint32_t __thiscall ZAllocMany_vf171(ZAllocMany* this, uint32_t flags);      // RET 4; EAX = this on EVERY path
//
//   0x004609C0(this);                                  // __thiscall, no stack args, RET 0 (the destructor body); its result is overwritten
//   if (flags & 1) {                                   // only the LOW BYTE's bit 0 is tested (`test byte ptr [esp+8],1`)
//       h = [0x006A8C88];                              // global function pointer (the assert / break handler, `void (*)()`, 2000+ sites in the exe use `mov eax,[0x6A8C88]; test; jz int3; call eax`)
//       if (h != 0) h();  else INT3;                   // `call eax` with no arguments (result ignored), or a breakpoint when no handler is installed
//   }
//   return this;                                       // `mov eax,esi`; the INT3 path falls through to the same return
//
// The computed call is `call eax` (the loaded global); the original never frees memory itself (the "delete" is the handler's business / asserted).
// Reproduced: the INT3 is a real `__debugbreak()` (the lab installs a vectored handler that resumes after the breakpoint; in the real game with no handler installed and no
// debugger the original raises the same EXCEPTION_BREAKPOINT).
// Not checkable: the register state (ECX/EDX) the handler sees (the original leaves whatever 0x004609C0 left there; the handler is assumed to take no arguments and to ignore
// registers), and what the real handler does.
// Global read: 0x006A8C88 (a plain dword; a function pointer, so the lab must give it a callable address).
// Verified in the function lab (tests/lab/ZAllocMany_vf171.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf171(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004609C0, self);
    if ((flags & 1u) != 0) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
        else __debugbreak();
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
