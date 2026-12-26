// FUN_004d44c0 -- 0x004D44C0 -- scalar deleting destructor of an unnamed elevator class (slot 1 of the vtable that starts at 0x00653030 (data reference 0x00653034; start inferred from the table layout); no direct caller): run the destructor body
// 0x004D45F0 and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall FUN_004d44c0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x004D45F0(this);                                  // __thiscall, no stack argument, plain RET (RET 0, reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (the int3 byte falls into `mov eax,esi`)
//
// Same shape and same assumption about the handler as CBar_dtor_CBar (a `void(*)()` that reads no register and no stack argument). The global is read once, only on the flag path.
// Convention from the asm (`mov esi,ecx`, `test byte [esp+8],1`, `ret 4`).
// Verified in the function lab (tests/lab/FUN_004d44c0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004d44c0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004D45F0, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
