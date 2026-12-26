// ZEventBase_dtor_ZEventBase -- 0x00422780 -- scalar deleting destructor of ZEventBase (vtable slot 0 at 0x0063F50C): run the destructor body 0x004227B0 and, when bit 0 of the flag
// argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall ZEventBase_dtor_ZEventBase(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x004227B0(this);                                   // __thiscall, no stack argument, plain RET (the destructor body; MSVC SEH frame); result dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (0x004227A0 falls into 0x004227A1 `mov eax,esi`)
//
// The handler is called with whatever ECX/EDX the preceding callee left (nothing is set up for it): it is assumed to be a `void(*)()` that reads no register and no stack argument
// (same assumption as ConstrainedParticleSystem_SetNumConstraints, which calls the same global); ESI (this) survives the call. The global is read once, only on the flag path.
// The MSVC 6 exception frame of the callee is not our concern (the callee is the original code).
// The INT3 path is driven in the lab with a vectored handler that continues after the breakpoint (the original and the reimplementation both execute the INT3).
// Only referenced from the vtable at 0x0063F50C (no direct caller), so the convention is decided from the asm: `mov esi,ecx`, `test byte [esp+8],1` = first stack argument, `ret 4`.
// Verified in the function lab (tests/lab/ZEventBase_dtor_ZEventBase.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZEventBase_dtor_ZEventBase(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004227B0, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
