// CStressMeter_dtor_CStressMeter -- 0x0055F970 -- scalar deleting destructor of CStressMeter (stressmeter.cpp; referenced only from a vtable slot, 0x0065D184): run the destructor body 0x0055F9A0
// and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall CStressMeter_dtor_CStressMeter(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x0055F9A0(this);                                  // __thiscall, no stack argument, plain RET (RET 0, reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (the int3 byte falls into `mov eax,esi`)
//
// The handler is called with whatever ECX/EDX the preceding callee left (nothing is set up for it): it is assumed to be a `void(*)()` that reads no register and no stack argument
// (same assumption as CCheckVisible_dtor_CCheckVisible, which calls the same global); ESI (this) survives the call. The global is read once, only on the flag path.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Size 39 = 0x0055F970..0x0055F996 including the INT3 byte at 0x0055F990 that the null-handler path executes.
// Verified in the function lab (tests/lab/CStressMeter_dtor_CStressMeter.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall CStressMeter_dtor_CStressMeter(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0055F9A0, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
