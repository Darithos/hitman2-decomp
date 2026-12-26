// FUN_00543380 -- 0x00543380 -- scalar deleting destructor of an unnamed class (vtable 0x0065B458) (referenced only from the vtable slot 0x0065B45C): run the destructor
// body 0x005433E0 and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall FUN_00543380(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x005433E0(this);                                   // __thiscall, no stack argument, plain RET (RET 0, reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (the INT3 byte is followed by `mov eax,esi`)
//
// Slot 1 of the vtable 0x0065B458 that the constructor stores into [this]: 1 (data ref 0x0065B45C; the constructor store `mov [esi],0x0065B458` is at 0x00542C2B).
// The handler is called with whatever ECX/EDX the preceding callee left (nothing is set up for it): it is assumed to be a `void(*)()` that reads no register and no stack argument
// (same assumption as CActionController_dtor_CActionController, which calls the same global); ESI (this) survives the call. The global is read once, only on the flag path.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/FUN_00543380.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00543380(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005433E0, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
