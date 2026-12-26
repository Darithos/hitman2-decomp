// CCreditsMenu_dtor_CCreditsMenu -- 0x005524F0 -- scalar deleting destructor of CCreditsMenu (slot 1 of the vtable 0x0065C488 that the constructor stores at 0x00552161; no direct caller):
// run the destructor body 0x00552700 and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall CCreditsMenu_dtor_CCreditsMenu(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x00552700(this);                                   // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (0x00552510 falls into 0x00552511 `mov eax,esi`)
//
// The handler is called with whatever ECX/EDX the preceding callee left (nothing is set up for it): assumed to be a `void(*)()` that reads no register and no stack argument (same
// assumption as CCutSequence_dtor_CCutSequence, which calls the same global); ESI (this) survives the call. The global is read once, only on the flag path.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/CCreditsMenu_dtor_CCreditsMenu.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall CCreditsMenu_dtor_CCreditsMenu(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00552700, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
