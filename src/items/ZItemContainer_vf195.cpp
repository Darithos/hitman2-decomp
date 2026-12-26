// ZItemContainer vtable slot 195 -- 0x00479770 -- scalar-deleting-destructor shape: run the destructor body, then (flag bit 0) call the global "INT3 handler" function pointer (the game never frees the object here).
//
//   uint32_t __thiscall ZItemContainer_vf195(ZItemContainer* this, uint32_t flags);     // RET 4; EAX = this on every path (`mov eax,esi`)
//
//   0x004797A0(ecx = this);                              // the destructor body (__thiscall, plain RET, no stack arg), result ignored
//   if (flags & 1) {                                     // `test byte ptr [esp+8],1`
//       h = [0x006A8C88];                                // g_pInt3Handler (void (*)()), read once
//       if (h != 0) h();                                 // `call eax`, no arguments, result ignored
//       else        INT3;                                // the original executes the breakpoint instruction and then falls through to the return
//   }
//   return this;
//
// EAX AT THE RET: `mov eax,esi` (this) at both exits, after the handler call / the INT3, so no callee result and no entry EAX reaches the caller: plain `uint32_t` = this.
// Unchecked by the lab (assumptions): at the handler call the original's ECX is the old SEH link left by 0x004797A0's epilogue (`mov ecx,[esp+8]`) and EDX/EAX are junk / the handler's own address; the
// handler is a `void(*)()` (see AllocEntity / ConstrainedParticleSystem_SetNumConstraints, which call the same pointer) and is assumed not to read ECX/EDX/EAX. Not reproduced here.
// The INT3 path is driven in the lab with a vectored handler that continues after the breakpoint (original and reimplementation both execute the INT3).
// Global read: 0x006A8C88 (function pointer, only when bit 0 of `flags` is set). Verified in the function lab (tests/lab/ZItemContainer_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemContainer_vf195(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004797A0, self);
    if ((flags & 1u) != 0u) {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn != 0u) {
            reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(fn))();
        } else {
            __debugbreak();                                     // INT3, execution continues after it
        }
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
